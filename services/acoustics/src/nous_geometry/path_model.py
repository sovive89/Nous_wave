"""Direct airborne paths with explicit, frequency-specific barrier losses."""
from dataclasses import dataclass
from math import isfinite, hypot
from shapely.geometry import LineString
@dataclass(frozen=True)
class Barrier:
    id: str
    start: tuple[float,float]
    end: tuple[float,float]
    loss_db: dict[int,float]

def direct_loss(source, receiver, barriers, band):
    if band <= 0: raise ValueError("Invalid frequency")
    if not all(isfinite(v) for v in (*source,*receiver)): raise ValueError("Invalid coordinate")
    if source == receiver: return 0., []
    ray = LineString([source,receiver])
    loss, crossed = 0., []
    for b in barriers:
        wall = LineString([b.start,b.end])
        if ray.crosses(wall):
            value = b.loss_db.get(band)
            if value is None or not isfinite(value) or value < 0:
                raise ValueError(f"Missing or invalid loss: {b.id} at {band} Hz")
            loss += value
            crossed.append(b.id)
        elif ray.intersects(wall):
            raise ValueError(f"Ambiguous boundary contact: {b.id}")
    return loss,crossed

def relative_level(source,receiver,barriers,band,reference_level):
    from math import log10
    if not isfinite(reference_level): raise ValueError("Invalid level")
    loss,crossed = direct_loss(source,receiver,barriers,band)
    distance = hypot(receiver[0]-source[0],receiver[1]-source[1])
    return {"level_db":reference_level-20*log10(max(1.,distance))-loss,
            "distance_m":distance,"barriers":crossed}
