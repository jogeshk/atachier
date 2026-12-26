from __future__ import annotations

from atachier._native.cpp.geometry import (
    batch_distance_packed,
    batch_intersection_area_packed,
    distance,
    intersection_area,
)
from atachier.core.bbox import BoundingBox

from ..base import GeometryBackend


class NativeGeometryBackend(GeometryBackend):
    """C++ native geometry backend."""

    name = "native"
    accelerated = True

    def intersection_area(
        self, ax, ay, aw, ah, bx, by, bw, bh
    ) -> float:
        return intersection_area(
            BoundingBox(ax, ay, aw, ah),
            BoundingBox(bx, by, bw, bh),
        )

    def distance(
        self, ax, ay, aw, ah, bx, by, bw, bh
    ) -> float:
        return distance(
            BoundingBox(ax, ay, aw, ah),
            BoundingBox(bx, by, bw, bh),
        )

    def batch_intersection_area(
            self, boxes_a, boxes_b
    ) -> list[float]:
        return list(batch_intersection_area_packed(boxes_a, boxes_b))

    def batch_distance(
            self, boxes_a, boxes_b
    ) -> list[float]:
        return list(batch_distance_packed(boxes_a, boxes_b))