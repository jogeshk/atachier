
from __future__ import annotations

from atachier.core.bbox import BoundingBox
from ..base import GeometryBackend


class CPUGeometryBackend(GeometryBackend):
    """Reference CPU geometry backend."""

    name = "cpu"
    accelerated = False

    def intersection_area(
        self,
        ax: float,
        ay: float,
        aw: float,
        ah: float,
        bx: float,
        by: float,
        bw: float,
        bh: float,
    ) -> float:
        a = BoundingBox(ax, ay, aw, ah)
        b = BoundingBox(bx, by, bw, bh)

        intersection = a.intersection(b)
        return 0.0 if intersection is None else intersection.area

    def distance(
        self,
        ax: float,
        ay: float,
        aw: float,
        ah: float,
        bx: float,
        by: float,
        bw: float,
        bh: float,
    ) -> float:
        a = BoundingBox(ax, ay, aw, ah)
        b = BoundingBox(bx, by, bw, bh)

        return a.distance_to(b)

    def batch_intersection_area(
        self, boxes_a, boxes_b
    ) -> list[float]:
        if len(boxes_a) != len(boxes_b):
            raise ValueError(
                "boxes_a and boxes_b must have equal lengths"
            )

        return [
            self.intersection_area(
                a.x, a.y, a.width, a.height,
                b.x, b.y, b.width, b.height,
            )
            for a, b in zip(boxes_a, boxes_b)
        ]

    def batch_distance(
        self, boxes_a, boxes_b
    ) -> list[float]:
        if len(boxes_a) != len(boxes_b):
            raise ValueError(
                "boxes_a and boxes_b must have equal lengths"
            )

        return [
            self.distance(
                a.x, a.y, a.width, a.height,
                b.x, b.y, b.width, b.height,
            )
            for a, b in zip(boxes_a, boxes_b)
        ]
