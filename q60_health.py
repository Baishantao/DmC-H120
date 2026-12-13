"""Low frequency resource sampling for Q60. No extra work on the render thread."""
import csv
import ctypes as c
import bisect
import threading
import time
from ctypes import wintypes as w


class Memory(c.Structure):
    _fields_ = [('cb', w.DWORD), ('faults', w.DWORD)] + [
        (k, c.c_size_t) for k in ('peak_ws', 'ws', 'peak_paged', 'paged',
                                  'peak_nonpaged', 'nonpaged', 'pagefile',
                                  'peak_pagefile', 'private')]


class CounterValue(c.Structure):
    _fields_ = [('status', w.DWORD), ('value', c.c_longlong)]


class CounterItem(c.Structure):
    _fields_ = [('name', c.c_wchar_p), ('data', CounterValue)]


class GpuMemory:
    """Sum Windows per-process GPU allocation counters across adapters."""
    def __init__(self, pid):
        self.prefix = f'pid_{pid}_'
        self.api = c.WinDLL('pdh.dll', winmode=0x800)
        self.query = w.HANDLE()
        self.counters = []
        if self.api.PdhOpenQueryW(None, 0, c.byref(self.query)):
            return
        for field in ('Dedicated Usage', 'Shared Usage'):
            counter = w.HANDLE()
            path = '\\GPU Process Memory(*)\\' + field
            if self.api.PdhAddEnglishCounterW(self.query, path, 0, c.byref(counter)):
                counter = None
            self.counters.append(counter)

    def read(self, counter):
        if not counter:
            return None
        size, n = w.DWORD(), w.DWORD()
        get = self.api.PdhGetFormattedCounterArrayW
        get(counter, 0x400, c.byref(size), c.byref(n), None)
        if not 0 < size.value <= 16*1024*1024:
            return None
        buf = c.create_string_buffer(size.value)
        if get(counter, 0x400, c.byref(size), c.byref(n), buf):
            return None
        items = (CounterItem*n.value).from_buffer(buf)
        values = [item.data.value for item in items if item.data.status in (0, 1)
                  and item.name and item.name.startswith(self.prefix)]
        return round(sum(values)/2**20, 1) if values else None

    def sample(self):
        if not self.query or self.api.PdhCollectQueryData(self.query):
            return [None]*2
        return [self.read(counter) for counter in self.counters]

    def close(self):
        if self.query:
            self.api.PdhCloseQuery(self.query)


class Nvidia:
    """Device-wide values for the first NVIDIA GPU, distinct from process counters."""
    def __init__(self):
        self.api = c.WinDLL('nvml.dll', winmode=0x800)
        self.dev = w.HANDLE()
        self.ready = self.api.nvmlInit_v2() == 0
        if self.ready and self.api.nvmlDeviceGetHandleByIndex_v2(0, c.byref(self.dev)):
            self.dev = w.HANDLE()

    def sample(self):
        out = [None]*5
        if not self.dev:
            return out
        util, num = (c.c_uint*2)(), c.c_uint()
        if not self.api.nvmlDeviceGetUtilizationRates(self.dev, util):
            out[0] = util[0]
        if not self.api.nvmlDeviceGetTemperature(self.dev, 0, c.byref(num)):
            out[1] = num.value
        if not self.api.nvmlDeviceGetClockInfo(self.dev, 0, c.byref(num)):
            out[2] = num.value
        mem = (c.c_ulonglong*3)()
        if not self.api.nvmlDeviceGetMemoryInfo(self.dev, mem):
            out[3:] = [round(mem[i]/2**20, 1) for i in (2, 0)]
        return out

    def close(self):
        if self.ready:
            self.api.nvmlShutdown()


def collect(p, run, stop):
    kernel = c.WinDLL('kernel32')
    handle = w.HANDLE(int(p._handle))
    m, count = Memory(), w.DWORD()
    m.cb = c.sizeof(m)
    sources = []
    try:
        for provider, width in ((lambda: GpuMemory(p.pid), 2), (Nvidia, 5)):
            try:
                source = provider()
            except (OSError, AttributeError):
                source = None
            sources.append((source, width))
        with (run/'resources.csv').open('w', newline='') as stream:
            writer = csv.writer(stream)
            writer.writerow(['unix_ms', 'private_MiB', 'working_set_MiB', 'handles',
                             'gpu_dedicated_MiB', 'gpu_shared_MiB', 'device_load_pct',
                             'device_temp_C', 'device_clock_MHz', 'device_used_MiB',
                             'device_total_MiB'])
            while not stop.is_set() and p.poll() is None:
                start = time.monotonic()
                row = [time.time_ns()//1000000]
                if kernel.K32GetProcessMemoryInfo(handle, c.byref(m), m.cb):
                    row += [round(m.private/2**20, 1), round(m.ws/2**20, 1)]
                else:
                    row += [None, None]
                row.append(count.value if kernel.GetProcessHandleCount(handle, c.byref(count)) else None)
                for source, width in sources:
                    try:
                        row.extend(source.sample() if source else [None]*width)
                    except (OSError, ValueError, AttributeError):
                        row.extend([None]*width)
                writer.writerow(row)
                stream.flush()
                stop.wait(max(0.1, 1 - (time.monotonic()-start)))
    finally:
        for source, _ in sources:
            if source:
                source.close()


def start_sampler(p, run):
    stop = threading.Event()
    thread = threading.Thread(target=collect, args=(p, run, stop), daemon=True)
    thread.start()
    return stop, thread


def write_timeline(run, frames, marks):
    """Line up one-second resource samples with foreground presents and compiler activity."""
    if not (run/'resources.csv').is_file():
        return
    compiling = []
    if (run/'compile.csv').is_file():
        with (run/'compile.csv').open() as stream:
            for row in csv.DictReader(stream):
                if row.get('type') in ('graphics', 'compute') and row.get('elapsed_us'):
                    end = int(row['end_unix_us'])
                    compiling.append((end-int(row['elapsed_us']), end))
    # Merge overlaps so parallel compiler work isn't counted twice.
    merged = []
    for a, b in sorted(compiling):
        if merged and a <= merged[-1][1]:
            merged[-1] = (merged[-1][0], max(merged[-1][1], b))
        else:
            merged.append((a, b))
    frames = sorted(frames)
    stamps = [t for t, _ in frames]
    with (run/'resources.csv').open() as src, (run/'timeline.csv').open('w', newline='') as dst:
        table = csv.DictReader(src)
        if not table.fieldnames:
            return
        out = csv.writer(dst)
        out.writerow(['seconds','foreground_fps','max_frame_ms','gt25ms','pipeline_ms','F9',*table.fieldnames])
        start = prev = None
        j = 0
        for row in table:
            if not row.get('unix_ms'):
                continue
            end = int(row['unix_ms'])*1000
            if start is None:
                start = end
                prev = end-1000000
            dur = [ms for _, ms in frames[bisect.bisect_right(stamps,prev):bisect.bisect_right(stamps,end)]]
            while j < len(merged) and merged[j][1] <= prev:
                j += 1
            busy = 0
            k = j
            while k < len(merged) and merged[k][0] < end:
                a, b = merged[k]
                busy += max(0, min(b, end)-max(a, prev))
                k += 1
            out.writerow([round((end-start)/1e6, 2),
                          round(len(dur)*1000/sum(dur), 2) if dur else '',
                          round(max(dur), 2) if dur else '', sum(ms>25 for ms in dur),
                          round(busy/1000, 2), int(any(prev < t <= end for t in marks)), *row.values()])
            prev = end
