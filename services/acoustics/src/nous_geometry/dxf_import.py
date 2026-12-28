"""Extract CAD linework for review; never infer walls from arbitrary lines."""
import math
import ezdxf

# DXF INSUNITS codes; unitless drawings require explicit scale.
METRES = {1: .0254, 2: .3048, 4: .001, 5: .01, 6: 1., 7: 1000.}

def import_dxf(path, metres_per_unit=None):
    doc = ezdxf.readfile(path)
    scale = metres_per_unit if metres_per_unit is not None else METRES.get(doc.units)
    if scale is None or not math.isfinite(scale) or scale <= 0:
        raise ValueError("Drawing requires a valid metric scale")
    segments, unsupported = [], {}
    def point(v):
        p = [float(v[0])*scale, float(v[1])*scale, float(v[2])*scale]
        if not all(map(math.isfinite,p)): raise ValueError("Invalid coordinate")
        return p
    for e in doc.modelspace():
        kind = e.dxftype()
        if kind == "LINE":
            segments.append({"start":point(e.dxf.start),"end":point(e.dxf.end),"layer":e.dxf.layer,"classification":"unreviewed"})
        else:
            unsupported[kind] = unsupported.get(kind,0)+1
    return {"units":"m","segments":segments,"unsupported":unsupported,"review_required":True}
