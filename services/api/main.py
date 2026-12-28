from pathlib import Path
from tempfile import TemporaryDirectory
from fastapi import FastAPI, UploadFile, File, HTTPException
from nous_geometry.dxf_import import import_dxf
app = FastAPI(title="NØuS WAVE CAD")
@app.post("/imports/dxf")
async def upload_dxf(file: UploadFile = File(...), metres_per_unit: float | None = None):
    if not (file.filename or "").lower().endswith(".dxf"):
        raise HTTPException(415, "DXF required")
    with TemporaryDirectory() as directory:
        path = Path(directory) / "drawing.dxf"
        total = 0
        with path.open("wb") as output:
            while chunk := await file.read(65536):
                total += len(chunk)
                if total > 20*1024*1024:
                    raise HTTPException(413, "File exceeds 20 MiB")
                output.write(chunk)
        try:
            from starlette.concurrency import run_in_threadpool
            return await run_in_threadpool(import_dxf, path, metres_per_unit)
        except (ValueError, OSError) as exc:
            raise HTTPException(422, "Invalid drawing or scale") from exc
