"""Metric site sensor positions, independent of floor and editor."""
from math import dist,hypot,isfinite
def sensor_pairs(positions, max_distance_m=None):
    if max_distance_m is not None and (not isfinite(max_distance_m) or max_distance_m<0):
        raise ValueError("Invalid distance")
    items=list(positions.items())
    for _,p in items:
        if len(p)!=3 or not all(isfinite(v) for v in p): raise ValueError("Expected finite XYZ")
    for i,(a,p) in enumerate(items):
        for b,q in items[i+1:]:
            d=dist(p,q)
            if max_distance_m is None or d<=max_distance_m:
                yield {"a":a,"b":b,"distance_m":d,"horizontal_m":hypot(p[0]-q[0],p[1]-q[1]),"vertical_m":abs(p[2]-q[2])}
