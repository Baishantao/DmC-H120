import csv,collections
def summary(run):
    events=collections.defaultdict(list)
    stages=['translate','module','graphics','compute']
    notes=[]
    with (run/'compile.csv').open() as f:
        for row in csv.DictReader(f):
            if not row.get('elapsed_us'): continue
            name=row['type']
            end=int(row['end_unix_us'])
            elapsed=int(row['elapsed_us'])
            if name in stages:
                events[name].append((end-elapsed,end))
            else:
                notes.append(f"{name} = {row['id']} ({elapsed/1000:.2f} ms)")
    for name,items in events.items():
        ms=[(b-a)/1000 for a,b in items]
        notes.append(f'{name}: {len(ms)} events, total {sum(ms):.2f} ms, max {max(ms):.2f} ms')
    if (run/'flip.csv').exists():
        with (run/'flip.csv').open() as f, (run/'overlap.csv').open('w',newline='') as out:
            writer=csv.writer(out)
            writer.writerow(['end_sec','flip_ms']+[k+'_ms' for k in stages]+['union_ms'])
            first=None
            for row in csv.DictReader(f):
                if not row.get('frame_ms'): continue
                end=int(row['unix_ms'])*1000
                if first is None: first=end
                dt=float(row['frame_ms'])
                if dt<50: continue
                begin=end-round(dt*1000)
                seg=[]
                times=[]
                for k in stages:
                    parts=[(max(a,begin),min(b,end)) for a,b in events[k] if b>begin and a<end]
                    seg.extend(parts)
                    times.append(sum(b-a for a,b in parts)/1000)
                cursor=begin
                total=0
                for a,b in sorted(seg):
                    total+=max(0,b-max(a,cursor))
                    cursor=max(cursor,b)
                writer.writerow([(end-first)/1e6,dt,*times,total/1000])
    print(*notes,sep='\n')
    (run/'shader-summary.txt').write_text('\n'.join(notes))
