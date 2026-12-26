
from __future__ import annotations

from atachier._native.rust import geometry as rust_geometry
from atachier.core.bbox import BoundingBox

from ..base import GeometryBackend


class RustGeometryBackend(GeometryBackend):
    """Rust native geometry backend."""

    name = "rust"
    accelerated = True

    def intersection_area(
        self, ax, ay, aw, ah, bx, by, bw, bh
    ) -> float:
        return rust_geometry.intersection_area(
            BoundingBox(ax, ay, aw, ah),
            BoundingBox(bx, by, bw, bh),
        )

    def distance(
        self, ax, ay, aw, ah, bx, by, bw, bh
    ) -> float:
        return rust_geometry.distance(
            BoundingBox(ax, ay, aw, ah),
            BoundingBox(bx, by, bw, bh),
        )

    
    def batch_intersection_area(
        self, boxes_a, boxes_b
    ) -> list[float]:
        return rust_geometry.batch_intersection_area(
            boxes_a, boxes_b
        )

    def batch_distance(
        self, boxes_a, boxes_b
    ) -> list[float]:
        return rust_geometry.batch_distance(
            boxes_a, boxes_b
        )

