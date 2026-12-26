
"""Geometry backend selection."""

from __future__ import annotations

from .base import GeometryBackend
from .cpu import CPUGeometryBackend


def select_geometry_backend(
    backend: str = "auto",
) -> GeometryBackend:
    """Select a geometry backend with automatic CPU fallback."""

    if not isinstance(backend, str):
        raise TypeError("backend must be a string")

    name = backend.strip().lower()

    if name == "cpu":
        return CPUGeometryBackend()

    if name == "rust":
        try:
            from .rust import RustGeometryBackend

            return RustGeometryBackend()
        except (ImportError, FileNotFoundError, OSError):
            raise RuntimeError(
                "The Atachier Rust geometry backend is unavailable."
            ) from None

    if name not in ("native", "auto"):
        raise ValueError(
            f"Unknown geometry backend: {backend!r}. "
            "Expected 'auto', 'cpu', 'native', or 'rust'."
        )

    try:
        from .native import NativeGeometryBackend

        return NativeGeometryBackend()

    except (ImportError, FileNotFoundError, OSError):
        if name == "auto":
            return CPUGeometryBackend()

        raise RuntimeError(
            "The Atachier native geometry backend is unavailable."
        ) from None
