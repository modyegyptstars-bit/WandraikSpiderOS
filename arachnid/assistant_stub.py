#!/usr/bin/env python3
"""
Arachnid Assistant stub - minimal on-device inference HTTP API.
This is a scaffold for the Arachnid multimodal assistant (text/voice).
Replace the model stub with an actual on-device model runtime (ONNX, TFLite, or custom).
"""

from fastapi import FastAPI
from pydantic import BaseModel
import uvicorn

app = FastAPI()

class Query(BaseModel):
    prompt: str
    modality: str = "text"  # "text" | "audio" | "visual"

@app.post("/v1/assist")
def assist(q: Query):
    # Minimal deterministic reply for prototyping
    return {"response": f"Arachnid (stub) received: {q.prompt[:200]}"}

if __name__ == "__main__":
    uvicorn.run(app, host="127.0.0.1", port=8025)