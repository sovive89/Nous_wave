import pytest
from nous_geometry.models import Floor, Material, Layer, Wall, Opening, Sensor
from nous_geometry.geometry import opening_distance, opposite_openings, sensor_distance

def test_opposite_doors_and_sensors():
    layer = Layer(material_id="brick", thickness=0.2)
    a = Wall(id="a", start=(0,0), end=(5,0), height=3, layers=[layer])
    b = Wall(id="b", start=(0,2.4), end=(5,2.4), height=3, layers=[layer])
    d1 = Opening(id="d1", wall_id="a", kind="door", offset=1, width=1, height=2.1, face=1)
    d2 = Opening(id="d2", wall_id="b", kind="door", offset=1, width=1, height=2.1, face=-1)
    s1 = Sensor(id="s1", wall_id="a", offset=2.5, height=2.6, face=1)
    s2 = Sensor(id="s2", wall_id="b", offset=2.5, height=2.6, face=-1)
    f = Floor(id="floor", materials=[Material(id="brick",name="Brick")], walls=[a,b], openings=[d1,d2], sensors=[s1,s2])
    assert opposite_openings(f,d1,d2)
    assert opening_distance(f,d1,d2)["minimum_m"] == pytest.approx(2.2)
    assert sensor_distance(f,s1,f,s2) == pytest.approx(2.2)
    assert not opposite_openings(f,d1,d2.model_copy(update={"offset":3}))
    assert Floor.model_validate_json(f.model_dump_json()) == f

def test_invalid_opening():
    w = Wall(id="a",start=(0,0),end=(2,0),height=3,layers=[Layer(material_id="m",thickness=.2)])
    with pytest.raises(ValueError, match="Opening outside"):
        Floor(id="f",materials=[Material(id="m",name="Material")],walls=[w],openings=[Opening(id="d",wall_id="a",kind="door",offset=1.5,width=1,height=2)])
