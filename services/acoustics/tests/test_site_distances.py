from nous_geometry.site_distances import sensor_pairs
def test_floors():
    r=list(sensor_pairs({"a":(0,0,0),"b":(4,0,3)}))
    assert r[0]["distance_m"]==5
    assert r[0]["vertical_m"]==3
    assert not list(sensor_pairs({"a":(0,0,0),"b":(4,0,3)},4))
