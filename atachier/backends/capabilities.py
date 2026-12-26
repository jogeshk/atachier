"""Capability descriptions for Atachier processing backends."""

from __future__ import annotations

from dataclasses import dataclass


@dataclass(frozen=True, slots=True)
class BackendCapabilities:
    """Describe the features supported by a processing backend."""

    name: str
    available: bool
    accelerated: bool
    batch_operations: bool = False
    simd: bool = False
    gpu: bool = False
    supported_operations: tuple[str, ...] = ()

    def supports(self, operation: str) -> bool:
        """Return whether this backend supports an operation."""
        return operation in self.supported_operations


CPU_CAPABILITIES = BackendCapabilities(
    name="cpu",
    available=True,
    accelerated=False,
    batch_operations=False,
    simd=False,
    gpu=False,
    supported_operations=(
        "intersection_area",
        "distance",
        "overlaps",
        "contains",
    ),
)

NATIVE_CAPABILITIES = BackendCapabilities(
    name="native",
    available=True,
    accelerated=True,
    batch_operations=True,
    simd=False,  # Static descriptor; runtime detection occurs below.
    gpu=False,
    supported_operations=(
        "intersection_area",
        "distance",
        "overlaps",
        "contains",
    ),
)

def detect_native_availability() -> bool:
    """Return True if the Atachier C++ geometry library can be loaded."""
    try:
        from atachier._native.cpp.geometry import _lib

        return _lib is not None
    except (ImportError, FileNotFoundError, OSError, AttributeError):
        return False


def detect_rust_availability() -> bool:
    """Return True if the Atachier Rust geometry library can be loaded."""
    try:
        from atachier._native.rust.geometry import _lib

        return _lib is not None
    except (ImportError, FileNotFoundError, OSError, AttributeError):
        return False


def detect_native_avx2() -> bool:
    """Return True only when the loaded native backend supports AVX2."""
    try:
        from atachier._native.cpp.geometry import has_avx2
        return bool(has_avx2())
    except (ImportError, FileNotFoundError, OSError, AttributeError):
        return False


def detect_backend_capabilities(
    backend: str = "auto",
) -> BackendCapabilities:
    """Return capabilities for the requested geometry backend."""

    if not isinstance(backend, str):
        raise TypeError("backend must be a string")

    name = backend.strip().lower()

    if name == "cpu":
        return CPU_CAPABILITIES

    
    if name == "rust":
        available = detect_rust_availability()

        return BackendCapabilities(
            name="rust",
            available=available,
            accelerated=available,
            batch_operations=available,
            simd=False,
            gpu=False,
            supported_operations=(
                "intersection_area",
                "distance",
            ) if available else (),
        )


    if name not in ("native", "auto"):
        raise ValueError(
            f"Unknown backend: {backend!r}. "
            "Expected 'auto', 'cpu', 'native', or 'rust'."
        )

    native_available = detect_native_availability()

    if name == "auto" and not native_available:
        return CPU_CAPABILITIES

    return BackendCapabilities(
        name="native",
        available=native_available,
        accelerated=native_available,
        batch_operations=native_available,
        simd=detect_native_avx2() if native_available else False,
        gpu=False,
        supported_operations=(
            "intersection_area",
            "distance",
            "overlaps",
            "contains",
        ) if native_available else (),
    )


@dataclass(frozen=True, slots=True)
class BackendDiagnostic:
    """Diagnostic information for one geometry backend."""

    name: str
    available: bool
    accelerated: bool
    simd: bool
    reason: str


def _check_backend(name: str) -> BackendDiagnostic:
    """Inspect a backend without raising expected loading errors."""

    if name == "cpu":
        return BackendDiagnostic(
            name="cpu",
            available=True,
            accelerated=False,
            simd=False,
            reason="Python CPU backend is available.",
        )

    try:
        if name == "native":
            from .native import NativeGeometryBackend

            NativeGeometryBackend()
            simd = detect_native_avx2()

        elif name == "rust":
            from .rust import RustGeometryBackend

            RustGeometryBackend()
            simd = False

        else:
            raise ValueError(f"Unknown backend: {name!r}")

    except (ImportError, FileNotFoundError, OSError, AttributeError) as exc:
        return BackendDiagnostic(
            name=name,
            available=False,
            accelerated=False,
            simd=False,
            reason=f"{type(exc).__name__}: {exc}",
        )

    return BackendDiagnostic(
        name=name,
        available=True,
        accelerated=True,
        simd=simd,
        reason="Backend loaded successfully.",
    )


def diagnose_geometry_backends() -> dict[str, BackendDiagnostic]:
    """Inspect every geometry backend."""

    return {
        name: _check_backend(name)
        for name in ("cpu", "native", "rust")
    }


def format_geometry_diagnostics() -> str:
    """Return a readable report of geometry backend availability."""

    diagnostics = diagnose_geometry_backends()

    lines = [
        "Atachier Geometry Diagnostics",
        "----------------------------",
    ]

    display_names = {
        "cpu": "CPU",
        "native": "C++ Native",
        "rust": "Rust",
    }

    for name, diagnostic in diagnostics.items():
        status = "Available" if diagnostic.available else "Unavailable"

        if diagnostic.simd:
            status += " (AVX2)"

        lines.append(f"{display_names[name]:10s}: {status}")

        if not diagnostic.available:
            lines.append(f"  Reason: {diagnostic.reason}")

    selected = "native" if diagnostics["native"].available else "cpu"

    lines.append(
        f"Auto      : {display_names[selected]}"
    )

    return "\n".join(lines)

