import pytest
from nous_geometry.materials import Assembly, starter_catalog, starter_assemblies
from nous_geometry.models import Layer

def test_starter_wall():
    catalog = starter_catalog()
    wall = starter_assemblies()[0]
    assert wall.thickness_m == pytest.approx(.15)
    assert wall.surface_mass(catalog) == pytest.approx(273)
    assert wall.rw_db is None
    assert wall.transmission_loss_db == {}

def test_unknown_density():
    wall = Assembly(id="w",name="Block",layers=[Layer(material_id="concrete_block",thickness=.14)])
    assert wall.surface_mass(starter_catalog()) is None

def test_acoustic_provenance():
    with pytest.raises(ValueError, match="provenance"):
        Assembly(id="w",name="Wall",layers=[Layer(material_id="concrete",thickness=.15)],rw_db=40)
