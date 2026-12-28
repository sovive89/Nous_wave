import pytest
from nous_geometry.bench import acquire,encode,decode,scenario,infer
@pytest.mark.parametrize("source",range(4))
def test_sources(source):
    assert scenario(source)==source
    assert scenario(source,offline=(0,))==source
    assert scenario(source,corrupt=(1,))==source
def test_ambiguity():
    assert infer([[1,1],[.5,.5]],[1,.5]) is None
def test_no_signal():
    assert infer([[1,0],[0,1]],[0,0]) is None
def test_clip():
    assert acquire(1,0,1.5).clipped>0
def test_crc():
    p=encode(acquire(1,0,.5))
    assert decode(p).rms==pytest.approx(.5/2**.5)
    with pytest.raises(ValueError):decode(p[:-1])
