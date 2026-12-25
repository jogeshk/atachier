"""
Core 2D geometry operations for Atachier.

This module provides the functional geometry API while BoundingBox
also exposes convenient instance methods.
"""

from __future__ import annotations

from atachier.core.bbox import BoundingBox


def intersection(
    first: BoundingBox,
    second: BoundingBox,
) -> BoundingBox | None:
    """Return the intersection of two bounding boxes."""
    return first.intersection(second)


def overlaps(
    first: BoundingBox,
    second: BoundingBox,
) -> bool:
    """Return True when two bounding boxes share positive area."""
    return first.overlaps(second)


def contains(
    outer: BoundingBox,
    inner: BoundingBox,
) -> bool:
    """Return True when ``outer`` completely contains ``inner``."""
    return outer.contains(inner)


def distance(
    first: BoundingBox,
    second: BoundingBox,
) -> float:
    """Return the minimum Euclidean distance between two boxes."""
    return first.distance_to(second)


def union(
    first: BoundingBox,
    second: BoundingBox,
) -> BoundingBox:
    """Return the smallest box containing both inputs."""
    return first.union(second)