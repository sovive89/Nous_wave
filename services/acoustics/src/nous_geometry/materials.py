"""Versioned material and assembly catalog; SI units."""
from pydantic import BaseModel, Field, model_validator
from .models import Material, Layer

class AcousticMaterial(Material):
    version: int = Field(default=1, ge=1)
    provenance: str = "unknown"
    young_modulus_pa: float | None = Field(default=None, gt=0)
    loss_factor: float | None = Field(default=None, ge=0)
    absorption_mounting: str | None = None

class Assembly(BaseModel):
    id: str
    name: str
    version: int = Field(default=1, ge=1)
    layers: list[Layer] = Field(min_length=1)
    transmission_loss_db: dict[int, float] = Field(default_factory=dict)
    rw_db: float | None = Field(default=None, ge=0)
    acoustic_source: str | None = None

    @model_validator(mode="after")
    def check_acoustics(self):
        if any(f <= 0 or not 0 <= v < float("inf") for f,v in self.transmission_loss_db.items()):
            raise ValueError("Invalid transmission loss")
        if (self.transmission_loss_db or self.rw_db is not None) and not self.acoustic_source:
            raise ValueError("Acoustic data requires provenance")
        return self

    @property
    def thickness_m(self):
        return sum(layer.thickness for layer in self.layers)

    def surface_mass(self, catalog: dict[str, Material]) -> float | None:
        total = 0.0
        for layer in self.layers:
            material = catalog[layer.material_id]
            if material.density is None:
                return None
            total += layer.thickness * material.density
        return total

def starter_catalog():
    # Illustrative engineering assumptions, not certified product data.
    rows = [
        ("concrete","Concreto armado",2500),
        ("solid_brick","Tijolo cerâmico maciço",1800),
        ("concrete_block","Bloco de concreto (densidade efetiva a confirmar)",None),
        ("mortar","Argamassa",1900),
        ("glass","Vidro",2500),
        ("wood","Madeira",650),
        ("gypsum","Gesso acartonado",800),
        ("mineral_wool","Lã mineral",50),
        ("air","Ar",1.2),
    ]
    return {key: AcousticMaterial(id=key,name=name,density=density,
        provenance="illustrative_assumption" if density is not None else "unknown",
        source="Valor preliminar não certificado; substituir por ficha técnica ou medição")
        for key,name,density in rows}

def starter_assemblies():
    return [
        Assembly(id="brick_plastered",name="Tijolo maciço com reboco bilateral (exemplo)",
            layers=[Layer(material_id="mortar",thickness=.015),
                    Layer(material_id="solid_brick",thickness=.12),
                    Layer(material_id="mortar",thickness=.015)]),
        Assembly(id="concrete_slab",name="Laje maciça (exemplo)",
            layers=[Layer(material_id="concrete",thickness=.15)]),
        Assembly(id="glass_panel",name="Vidro simples (exemplo)",
            layers=[Layer(material_id="glass",thickness=.008)]),
    ]
