"""Deterministic software-only bench; not an electrical or RS485 emulator."""
import math
import struct
import binascii
from dataclasses import dataclass
@dataclass(frozen=True)
class Reading:
    address:int
    tick:int
    rms:float
    peak:float
    clipped:int

def acquire(address,tick,amplitude,frequency=1000,rate=8000,count=256):
    if not 0<=amplitude<=2 or not 0<frequency<rate/2 or count<2:
        raise ValueError("invalid synthetic signal")
    raw=[amplitude*math.sin(2*math.pi*frequency*i/rate) for i in range(count)]
    samples=[max(-1.,min(1.,x)) for x in raw]
    mean=sum(samples)/count
    return Reading(address,tick,math.sqrt(sum((x-mean)**2 for x in samples)/count),max(map(abs,samples)),sum(abs(x)>=.99 for x in samples))

def encode(r):
    body=struct.pack("<IIffI",r.address,r.tick,r.rms,r.peak,r.clipped)
    return body+struct.pack("<H",binascii.crc_hqx(body,0xffff))

def decode(packet):
    if len(packet)!=22 or binascii.crc_hqx(packet[:-2],0xffff)!=int.from_bytes(packet[-2:],"little"):
        raise ValueError("corrupt bench frame")
    return Reading(*struct.unpack("<IIffI",packet[:-2]))

def infer(matrix, readings, ambiguity=.05, max_residual=.15):
    """Single-source fit in energy units; reject ambiguous or poor fits."""
    if not matrix or not matrix[0] or len(matrix)!=len(readings):
        raise ValueError("shape mismatch")
    n=len(matrix[0])
    if any(len(row)!=n or any(not math.isfinite(v) or v<0 for v in row) for row in matrix):
        raise ValueError("invalid matrix")
    active=[i for i,v in enumerate(readings) if v is not None]
    if any(not math.isfinite(readings[i]) or readings[i]<0 for i in active):
        raise ValueError("invalid readings")
    power=sum(readings[i]**2 for i in active)
    if len(active)<2 or power<=0:return None
    scores=[]
    for j in range(n):
        norm=sum(matrix[i][j]**2 for i in active)
        if norm<=0:continue
        a=sum(matrix[i][j]*readings[i] for i in active)/norm
        err=sum((readings[i]-a*matrix[i][j])**2 for i in active)/power
        scores.append((err,j))
    scores.sort()
    if not scores or scores[0][0]>max_residual:return None
    if len(scores)>1 and scores[1][0]-scores[0][0]<ambiguity:return None
    return scores[0][1]

def scenario(source,offline=(),corrupt=()):
    matrix=[[1,.18,.07,.04],[.18,1,.04,.07],[.07,.04,1,.18],[.04,.07,.18,1]]
    readings=[]
    for i,row in enumerate(matrix):
        if i in offline:readings.append(None);continue
        packet=encode(acquire(i+1,1000,math.sqrt(row[source])))
        if i in corrupt:packet=bytes([packet[0]^1])+packet[1:]
        try:readings.append(decode(packet).rms**2)
        except ValueError:readings.append(None)
    return infer(matrix,readings)
