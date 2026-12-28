from typing import Literal
from pydantic import BaseModel, Field, FiniteFloat, model_validator
from shapely.geometry import Polygon

Point = tuple[FiniteFloat, FiniteFloat]

class Material(BaseModel):
    id: str
    name: str
    density: float | None = Field(default=None, gt=0)
    absorption: dict[int, float] = Field(default_factory=dict)
    source: str | None = None

    @model_validator(mode="after")
    def validate_absorption(self):
        if any(f <= 0 or not 0 <= a <= 1 for f, a in self.absorption.items()):
            raise ValueError("Invalid absorption coefficient or frequency")
        return self

class Layer(BaseModel):
    material_id: str
    thickness: float = Field(gt=0)

class Wall(BaseModel):
    id: str
    start: Point
    end: Point
    height: float = Field(gt=0)
    layers: list[Layer] = Field(min_length=1)

    @model_validator(mode="after")
    def validate_length(self):
        if self.start == self.end:
            raise ValueError("Zero-length wall")
        return self

class Opening(BaseModel):
    id: str
    wall_id: str
    kind: Literal["door", "window", "elevator", "open_boundary"]
    offset: float = Field(ge=0)
    width: float = Field(gt=0)
    sill: float = Field(default=0, ge=0)
    height: float = Field(gt=0)
    face: Literal[-1, 1] = 1

class Sensor(BaseModel):
    id: str
    wall_id: str
    offset: float = Field(ge=0)
    height: float = Field(ge=0)
    face: Literal[-1, 1] = 1

class Space(BaseModel):
    id: str
    kind: Literal["apartment", "room", "corridor", "hall", "elevator", "stairs", "external", "balcony"]
    boundary: list[Point] = Field(min_length=3)

    @model_validator(mode="after")
    def validate_polygon(self):
        p = Polygon(self.boundary)
        if not p.is_valid or p.area <= 0:
            raise ValueError("Invalid space polygon")
        return self

class Floor(BaseModel):
    id: str
    elevation: FiniteFloat = 0
    materials: list[Material] = Field(default_factory=list)
    walls: list[Wall] = Field(default_factory=list)
    openings: list[Opening] = Field(default_factory=list)
    sensors: list[Sensor] = Field(default_factory=list)
    spaces: list[Space] = Field(default_factory=list)

    @model_validator(mode="after")
    def validate_references(self):
        from math import dist
        for collection in (self.materials, self.walls, self.openings, self.sensors, self.spaces):
            if len({x.id for x in collection}) != len(collection):
                raise ValueError("Duplicate ID")
        walls = {w.id: w for w in self.walls}
        materials = {m.id for m in self.materials}
        for w in self.walls:
            if any(l.material_id not in materials for l in w.layers):
                raise ValueError("Unknown material")
        for o in self.openings:
            w = walls.get(o.wall_id)
            if w is None or o.offset + o.width > dist(w.start, w.end) + 1e-9 or o.sill + o.height > w.height + 1e-9:
                raise ValueError("Opening outside host wall")
        for s in self.sensors:
            w = walls.get(s.wall_id)
            if w is None or s.offset > dist(w.start, w.end) + 1e-9 or s.height > w.height + 1e-9:
                raise ValueError("Sensor outside host wall")
        return self
