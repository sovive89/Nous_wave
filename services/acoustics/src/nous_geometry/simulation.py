"""Preliminary direct-path energy model, not a validated building solver."""
from dataclasses import dataclass
from math import dist, isfinite
from typing import Mapping

@dataclass(frozen=True)
class Source:
    id: str
    xyz: tuple[float,float,float]

@dataclass(frozen=True)
class Receiver:
    id: str
    xyz: tuple[float,float,float]

def transfer_matrix(sources: list[Source], receivers: list[Receiver],
                    frequencies: list[int],
                    path_loss_db: Mapping[tuple[str,str,int],float],
                    reference_distance_m: float = 1.0):
    """Return band -> receiver rows x source columns, linear energy gains.

    Losses must be supplied explicitly, including zero for known unobstructed
    paths. Unknown paths are rejected, never silently treated as transparent.
    Reference is free-field level at reference_distance_m. No near-field model.
    """
    if not isfinite(reference_distance_m) or reference_distance_m <= 0:
        raise ValueError("Invalid reference distance")
    if not sources or not receivers or not frequencies:
        raise ValueError("Empty simulation")
    if len(set(frequencies)) != len(frequencies) or any(f <= 0 for f in frequencies):
        raise ValueError("Invalid frequencies")
    for group in (sources,receivers):
        if len({p.id for p in group}) != len(group):
            raise ValueError("Duplicate point ID")
        if any(len(p.xyz)!=3 or not all(isfinite(x) for x in p.xyz) for p in group):
            raise ValueError("Invalid coordinates")
    result = {}
    for f in frequencies:
        rows = []
        for r in receivers:
            row = []
            for s in sources:
                key = (s.id,r.id,f)
                if key not in path_loss_db:
                    raise ValueError(f"Unknown path loss: {key}")
                loss = path_loss_db[key]
                if not isfinite(loss) or loss < 0:
                    raise ValueError("Invalid path loss")
                d = max(dist(s.xyz,r.xyz),reference_distance_m)
                row.append((reference_distance_m/d)**2 * 10**(-loss/10))
            rows.append(row)
        result[f] = rows
    return result

def predict_energy(matrix, source_energy):
    if any(not isfinite(x) or x < 0 for x in source_energy):
        raise ValueError("Invalid source energy")
    if any(len(row)!=len(source_energy) for row in matrix):
        raise ValueError("Matrix dimension mismatch")
    if any(not isfinite(v) or v < 0 for row in matrix for v in row):
        raise ValueError("Invalid transfer gain")
    return [sum(h*x for h,x in zip(row,source_energy)) for row in matrix]
