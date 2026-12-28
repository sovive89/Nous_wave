import pytest
ezdxf = pytest.importorskip("ezdxf")
from nous_geometry.dxf_import import import_dxf

def test_metric_line(tmp_path):
    doc = ezdxf.new()
    doc.units = 4
    doc.modelspace().add_line((0,0,0),(2000,0,0))
    path = tmp_path / "test.dxf"
    doc.saveas(path)
    result = import_dxf(path)
    assert result["segments"][0]["end"] == [2,0,0]
    assert result["review_required"]
    assert result["segments"][0]["classification"] == "unreviewed"

def test_unknown_scale(tmp_path):
    doc = ezdxf.new()
    doc.units = 0
    path = tmp_path / "test.dxf"
    doc.saveas(path)
    with pytest.raises(ValueError):
        import_dxf(path)
