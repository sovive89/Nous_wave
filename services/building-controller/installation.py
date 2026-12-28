"""Canonical installation record; immutable revisions must be persisted by caller."""
from uuid import UUID
from pydantic import BaseModel, Field, ConfigDict
from typing import Literal
class Channel(BaseModel):
    model_config=ConfigDict(frozen=True,allow_inf_nan=False)
    name:Literal["MIC1","MIC2","PZ1","PZ2"]
    model:str=Field(min_length=1)
    material_id:UUID|None=None
    calibration_revision:int=Field(ge=0)
class Installation(BaseModel):
    model_config=ConfigDict(frozen=True,allow_inf_nan=False)
    installation_id:UUID
    device_id:UUID
    gateway_id:UUID
    condominium_id:UUID
    building_id:UUID
    floor_id:UUID
    unit_id:UUID|None=None
    typology_id:UUID|None=None
    plan_id:UUID
    geometry_revision:int=Field(gt=0,le=4294967295)
    revision:int=Field(gt=0,le=4294967295)
    address:int=Field(gt=0,le=4294967295)
    xyz_m:tuple[float,float,float]
    wall_id:UUID|None=None
    assembly_id:UUID|None=None
    orientation_deg:float=Field(ge=0,lt=360)
    channels:tuple[Channel,Channel,Channel,Channel]
    def device_config(self):
        if {c.name for c in self.channels}!={"MIC1","MIC2","PZ1","PZ2"}:
            raise ValueError("Four distinct channels required")
        return {"schema":1,"revision":self.revision,"address":self.address,
                "installation_id":str(self.installation_id),"device_id":str(self.device_id),
                "gateway_id":str(self.gateway_id),"geometry_revision":self.geometry_revision}
