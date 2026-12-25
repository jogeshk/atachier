from __future__ import annotations

from .bbox import BoundingBox


def _validate_boxes(a: BoundingBox, b: BoundingBox) -> None:
    if not isinstance(a, BoundingBox):
        raise TypeError("a must be a BoundingBox")

    if not isinstance(b, BoundingBox):
        raise TypeError("b must be a BoundingBox")

    if a.coordinate_system != b.coordinate_system:
        raise ValueError(
            "BoundingBox coordinate systems must match"
        )


def left_of(a: BoundingBox, b: BoundingBox) -> bool:
    """Return True when A is entirely to the left of B."""
    _validate_boxes(a, b)
    return a.x2 <= b.x


def right_of(a: BoundingBox, b: BoundingBox) -> bool:
    """Return True when A is entirely to the right of B."""
    _validate_boxes(a, b)
    return a.x >= b.x2


def above(a: BoundingBox, b: BoundingBox) -> bool:
    """Return True when A is entirely above B."""
    _validate_boxes(a, b)
    return a.y2 <= b.y


def below(a: BoundingBox, b: BoundingBox) -> bool:
    """Return True when A is entirely below B."""
    _validate_boxes(a, b)
    return a.y >= b.y2


def inside(a: BoundingBox, b: BoundingBox) -> bool:
    """Return True when A is contained inside B."""
    _validate_boxes(a, b)
    return b.contains(a)


def contains(a: BoundingBox, b: BoundingBox) -> bool:
    """Return True when A contains B."""
    _validate_boxes(a, b)
    return a.contains(b)


def overlaps(a: BoundingBox, b: BoundingBox) -> bool:
    """Return True when A and B have positive-area overlap."""
    _validate_boxes(a, b)
    return a.overlaps(b)


def near(a: BoundingBox, b: BoundingBox, threshold: float) -> bool:
    """
    Return True when the Euclidean distance between A and B
    is less than or equal to the supplied threshold.
    """
    _validate_boxes(a, b)

    if not isinstance(threshold, (int, float)):
        raise TypeError("threshold must be a number")

    if threshold < 0:
        raise ValueError("threshold must be non-negative")

    return a.distance_to(b) <= threshold