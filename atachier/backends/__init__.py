
"""Atachier processing backends."""

from .base import GeometryBackend
from .cpu import CPUGeometryBackend
from .selection import select_geometry_backend

from .capabilities import (
    BackendCapabilities,
    CPU_CAPABILITIES,
    NATIVE_CAPABILITIES,
    detect_native_availability,
    detect_native_avx2,
    detect_rust_availability,
    detect_backend_capabilities,
)

__all__ = [
    "GeometryBackend",
    "CPUGeometryBackend",
    "select_geometry_backend",
    "BackendCapabilities",
    "CPU_CAPABILITIES",
    "NATIVE_CAPABILITIES",
    "detect_native_availability",
    "detect_native_avx2",
    "detect_rust_availability",
    "detect_backend_capabilities",
]
