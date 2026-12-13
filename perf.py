from pathlib import Path
import ctypes as c, time, csv, statistics, bisect
from ctypes import wintypes as w
k=c.WinDLL('kernel32',use_last_error=True)
u=c.WinDLL('user32')
u.GetForegroundWindow.restype=w.HWND
u.GetWindowThreadProcessId.argtypes=[w.HWND,c.POINTER(w.DWORD)]
def monitor(p,run):
    handle=w.HANDLE(int(p._handle))
    io=(c.c_ulonglong*6)()
    times=(c.c_ulonglong*4)()
    owner=w.DWORD()
    down=False
    with (run/'samples.csv').open('w',newline='') as f:
        out=csv.writer(f)
        out.writerow(['ms','cpu_ms','read_bytes','write_bytes','reads','foreground','mark'])
        i=0
        while p.poll() is None:
            if not k.GetProcessIoCounters(handle,c.byref(io)) or not k.GetProcessTimes(handle,*[c.byref(times,j*8) for j in range(4)]):
                raise c.WinError(c.get_last_error())
            owner.value=0
            u.GetWindowThreadProcessId(u.GetForegroundWindow(),c.byref(owner))
            active=owner.value==p.pid
            pressed=active and bool(u.GetAsyncKeyState(0x78)&0x8000)
            out.writerow([time.time_ns()//1000000,(times[2]+times[3])/10000,io[3],io[4],io[0],int(active),int(pressed and not down)])
            down=pressed
            i+=1
            if i%20==0: f.flush()
            time.sleep(.05)
def report(run,dest):
    with (run/'flip.csv').open() as f:
        frames=[(int(r['unix_ms']),float(r['frame_ms'])) for r in csv.DictReader(f) if r.get('frame_ms')]
    if not frames: return
    samples=[]
    if (run/'samples.csv').exists():
        with (run/'samples.csv').open() as f: samples=[list(map(float,r)) for r in list(csv.reader(f))[1:]]
    ts=[s[0] for s in samples]
    marks=[s[0] for s in samples if s[-1]]
    start=frames[0][0]
    ms=sorted(x for t,x in frames)
    lines=[f'frames={len(ms)} median_ms={statistics.median(ms):.2f} p99_ms={ms[int(.99*len(ms))]:.2f} max_ms={max(ms):.2f}']
    lines.append(' '.join(f'>={n}ms: {len(ms)-bisect.bisect_left(ms,n)}' for n in (50,100,250,500,1000)))
    lines.append('F9 seconds: '+str([round((m-start)/1000,2) for m in marks]))
    with (dest/'stalls.csv').open('w',newline='') as f:
        out=csv.writer(f)
        out.writerow(['end_sec','frame_ms','window_ms','cpu_core_equiv','read_MiB','write_MiB','reads','foreground_all','F9_offset_sec'])
        for t,x in frames:
            if x<100: continue
            row=[round((t-start)/1000,3),x]
            a,b=bisect.bisect_right(ts,t-x)-1,bisect.bisect_left(ts,t)
            if 0<=a<b<len(ts):
                dt,cpu,rd,wr,n=[samples[b][j]-samples[a][j] for j in range(5)]
                if dt>0: row.extend([dt,round(cpu/dt,2),round(rd/2**20,3),round(wr/2**20,3),n,int(all(s[5] for s in samples[a:b+1])),next((round((m-t)/1000,3) for m in marks if t-x<=m<=t+5000),'')])
            out.writerow(row)
    print(*lines,sep='\n')
    (dest/'summary.txt').write_text('\n'.join(lines))
