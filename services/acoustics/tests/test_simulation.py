import pytest
from nous_geometry.simulation import Source, Receiver, transfer_matrix, predict_energy

def test_direct_and_attenuated_paths():
    s = [Source("a",(0,0,0)),Source("b",(0,2,0))]
    r = [Receiver("r",(2,0,0))]
    h = transfer_matrix(s,r,[500],{("a","r",500):0,("b","r",500):10})[500]
    assert h[0] == pytest.approx([.25,.0125])
    assert predict_energy(h,[4,8]) == pytest.approx([1.1])

def test_unknown_path_is_not_transparent():
    with pytest.raises(ValueError,match="Unknown path"):
        transfer_matrix([Source("a",(0,0,0))],[Receiver("r",(2,0,0))],[500],{})
