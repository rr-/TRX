#!/usr/bin/env python3
"""Compare two level-dump directories. usage: compare_dumps.py A B [mod...]"""
import os, re, sys, collections

def parse(path):
    recs = collections.OrderedDict()
    cur = None
    obj = None
    anim_n = 0
    with open(path) as f:
        for line in f:
            line = line.rstrip("\n")
            if not line.startswith(" "):
                w = line.split()
                kind = w[0]
                if kind == "animtex":
                    key = ("animtex", anim_n); anim_n += 1
                elif kind == "mesh":
                    key = ("mesh", w[1])
                elif kind == "anim":
                    key = ("anim", w[1])
                elif kind in ("object", "static", "sprites", "sample"):
                    key = (kind, " ".join(w[1:2]) if kind != "sprites" else " ".join(w[1:2]))
                else:
                    key = (kind, line)
                cur = key
                recs[key] = [line]
            else:
                recs[cur].append(line)
    return recs

num = re.compile(r"-?\d+")

def field_diff(a, b, stats, kind):
    # a, b: lines; compare token-wise; record per (kind, field-name) differences
    ta = re.split(r"[ ,;=]", a.strip()); tb = re.split(r"[ ,;=]", b.strip())
    if len(ta) != len(tb):
        stats[(kind, "shape")][0] += 1
        return
    name = ta[0]
    for i, (x, y) in enumerate(zip(ta, tb)):
        if x != y:
            ent = stats[(kind, name)]
            ent[0] += 1
            if num.fullmatch(x) and num.fullmatch(y):
                d = abs(int(x) - int(y))
                ent[1] = max(ent[1], d)
                ent[2] += d
            break

def header_fields(a, b, stats, kind):
    pa = dict(t.split("=", 1) for t in a.split() if "=" in t)
    pb = dict(t.split("=", 1) for t in b.split() if "=" in t)
    for k in sorted(set(pa) | set(pb)):
        x, y = pa.get(k), pb.get(k)
        if x != y:
            ent = stats[(kind, "hdr." + k)]
            ent[0] += 1
            try:
                d = abs(int(x) - int(y)); ent[1] = max(ent[1], d); ent[2] += d
            except Exception:
                pass

def compare(pa, pb, stats, examples):
    A, B = parse(pa), parse(pb)
    for key in A.keys() | B.keys():
        kind = key[0]
        if key not in B:
            stats[(kind, "only-in-A")][0] += 1; examples[(kind, "only-in-A")].append(key); continue
        if key not in A:
            stats[(kind, "only-in-B")][0] += 1; examples[(kind, "only-in-B")].append(key); continue
        la, lb = A[key], B[key]
        if la == lb:
            stats[(kind, "same")][0] += 1; continue
        stats[(kind, "differs")][0] += 1
        examples[(kind, "differs")].append(key)
        header_fields(la[0], lb[0], stats, kind)
        if len(la) != len(lb):
            stats[(kind, "line-count")][0] += 1
        for x, y in zip(la[1:], lb[1:]):
            if x != y:
                field_diff(x, y, stats, kind)

def main():
    A, B = sys.argv[1], sys.argv[2]
    mods = sys.argv[3:] or sorted(os.listdir(A))
    for mod in mods:
        stats = collections.defaultdict(lambda: [0, 0, 0])
        ex = collections.defaultdict(list)
        files = sorted(f for f in os.listdir(os.path.join(A, mod)) if "--" in f)
        missing = 0
        for f in files:
            pb = os.path.join(B, mod, f)
            if not os.path.exists(pb):
                missing += 1; continue
            compare(os.path.join(A, mod, f), pb, stats, ex)
        print(f"== {mod}: {len(files)} levels, missing in B: {missing}")
        for (kind, name), (n, mx, tot) in sorted(stats.items()):
            if name == "same":
                print(f"  {kind:8s} same={n}")
            else:
                extra = f" max|d|={mx} sum|d|={tot}" if mx or tot else ""
                print(f"  {kind:8s} {name:18s} {n}{extra}")
        for k, v in sorted(ex.items()):
            if k[1] in ("only-in-A", "only-in-B", "differs"):
                print("   e.g.", k, v[:4])

main()
