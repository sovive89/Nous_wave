import pytest
from nous_geometry.path_model import Barrier, relative_level
def test_crossing():
    b=Barrier("wall",(2,-1),(2,1),{1000:20})
    r=relative_level((0,0),(4,0),[b],1000,80)
    assert r["level_db"] == pytest.approx(47.9588)
    assert r["barriers"] == ["wall"]
def test_missing():
    b=Barrier("wall",(2,-1),(2,1),{})
    with pytest.raises(ValueError):
        relative_level((0,0),(4,0),[b],1000,80)
def test_clear():
    assert relative_level((0,0),(10,0),[],1000,80)["level_db"] == 60
