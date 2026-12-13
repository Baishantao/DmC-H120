"""Measure intervals between driver-reported first pixels, independent of CPU flips."""
import bisect
import csv
import statistics
import sys
from pathlib import Path


def rows(path, *keys):
    if not path.is_file():
        return
    with path.open(newline='') as stream:
        for row in csv.DictReader(stream):
            try:
                yield tuple(int(row[k]) for k in keys)
            except (ValueError, TypeError, KeyError):
                continue


def stats(label, values):
    if not values:
        return label + ' no valid intervals'
    v = sorted(values)
    return (f'{label} n={len(v)} fps={1000*len(v)/sum(v):.2f} '
            f'p01_ms={v[len(v)//100]:.2f} median_ms={statistics.median(v):.2f} '
            f'p99_ms={v[int(len(v)*.99)]:.2f} max_ms={v[-1]:.2f} '
            f'gt25ms={len(v)-bisect.bisect_right(v,25)} ge50ms={len(v)-bisect.bisect_left(v,50)}')


def display_report(run):
    submit = dict(rows(run/'present.csv', 'id', 'unix_us'))
    times, inactive, marks = [], [0], []
    for ms, active, mark in rows(run/'samples.csv', 'ms', 'foreground', 'mark'):
        times.append(ms * 1000)
        inactive.append(inactive[-1] + (not active))
        if mark:
            marks.append(times[-1])
    intervals, foreground = [], []
    missing = resets = 0
    prev = None
    for pid, domain, clock, px, done in rows(run/'display.csv', 'id', 'domain', 'clock', 'pixel_out', 'complete'):
        if not done:
            continue
        if not px:
            missing += 1
            continue
        end = submit.get(pid)
        if prev:
            last, source, stamp, start = prev
            if pid > last and source == (domain, clock) and px > stamp:
                dt = (px-stamp)/1e6
                intervals.append(dt)
                if start and end and start <= end and times:
                    a = bisect.bisect_right(times, start)-1
                    b = bisect.bisect_left(times, end)
                    if 0 <= a <= b < len(times) and inactive[b+1] == inactive[a]:
                        foreground.append((end, dt))
            else:
                resets += 1
        prev = pid, (domain, clock), px, end
    lines = [f'completed_without_pixel_time={missing} discontinuities={resets}',
             stats('all_including_load_exit', intervals)]
    if times:
        lines.append(stats('foreground', [dt for _, dt in foreground]))
        for i, t in enumerate(marks, 1):
            lines.append(stats(f'F9_{i}_previous_5s', [dt for end, dt in foreground if t-5000000 <= end <= t]))
    (run/'display-summary.txt').write_text('\n'.join(lines)+'\n', encoding='utf8')
    print(*lines, sep='\n')
    if (run/'resources.csv').exists():
        from q60_health import write_timeline
        write_timeline(run, foreground, marks)


if __name__ == '__main__':
    display_report(Path(sys.argv[1]))
