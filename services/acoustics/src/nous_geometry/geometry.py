from math import dist
from shapely.geometry import LineString
from .models import Floor, Opening, Sensor, Wall

def wall(floor: Floor, wall_id: str) -> Wall:
    return next(w for w in floor.walls if w.id == wall_id)

def point(w: Wall, offset: float, face: int):
    length = dist(w.start, w.end)
    dx = (w.end[0] - w.start[0]) / length
    dy = (w.end[1] - w.start[1]) / length
    half = sum(l.thickness for l in w.layers) / 2
    return (w.start[0] + dx * offset - dy * face * half,
            w.start[1] + dy * offset + dx * face * half)

def opening_segment(floor: Floor, o: Opening):
    w = wall(floor, o.wall_id)
    return LineString([point(w, o.offset, o.face), point(w, o.offset + o.width, o.face)])

def opening_distance(floor: Floor, a: Opening, b: Opening):
    sa, sb = opening_segment(floor, a), opening_segment(floor, b)
    return {"minimum_m": sa.distance(sb), "center_m": sa.centroid.distance(sb.centroid)}

def opposite_openings(floor: Floor, a: Opening, b: Opening, tolerance: float = 0.1):
    # Parallel, inward-facing, projected overlap; not an acoustic visibility test.
    wa, wb = wall(floor, a.wall_id), wall(floor, b.wall_id)
    if wa.id == wb.id:
        return False
    def normal(w, face):
        length = dist(w.start, w.end)
        return (-(w.end[1]-w.start[1])*face/length, (w.end[0]-w.start[0])*face/length)
    na, nb = normal(wa,a.face), normal(wb,b.face)
    if sum(x*y for x,y in zip(na,nb)) > -1+tolerance:
        return False
    sa,sb = opening_segment(floor,a),opening_segment(floor,b)
    delta = (sb.centroid.x-sa.centroid.x,sb.centroid.y-sa.centroid.y)
    if sum(x*y for x,y in zip(na,delta)) <= 0 or sum(x*y for x,y in zip(nb,delta)) >= 0:
        return False
    tangent = (na[1],-na[0])
    def interval(s):
        return sorted(sum(x*y for x,y in zip(tangent,p)) for p in s.coords)
    ia,ib=interval(sa),interval(sb)
    return min(ia[1],ib[1]) > max(ia[0],ib[0])

def sensor_distance(floor_a: Floor, a: Sensor, floor_b: Floor, b: Sensor):
    pa = (*point(wall(floor_a,a.wall_id),a.offset,a.face), floor_a.elevation+a.height)
    pb = (*point(wall(floor_b,b.wall_id),b.offset,b.face), floor_b.elevation+b.height)
    return dist(pa,pb)
