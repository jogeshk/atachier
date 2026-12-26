
from __future__ import annotations

from abc import ABC, abstractmethod
from collections.abc import Sequence


class GeometryBackend(ABC):
    """Interface for Atachier geometry backends."""

    name: str = "unknown"
    accelerated: bool = False

    @abstractmethod
    def intersection_area(
        self, ax, ay, aw, ah, bx, by, bw, bh
    ) -> float:
        """Calculate intersection area of two boxes."""

    @abstractmethod
    def distance(
        self, ax, ay, aw, ah, bx, by, bw, bh
    ) -> float:
        """Calculate distance between bounding boxes."""

    def batch_intersection_area(
        self,
        boxes_a: Sequence,
        boxes_b: Sequence,
    ) -> list[float]:
        if len(boxes_a) != len(boxes_b):
            raise ValueError("Box sequences must have equal lengths")

        return [
            self.intersection_area(
                a.x, a.y, a.width, a.height,
                b.x, b.y, b.width, b.height,
            )
            for a, b in zip(boxes_a, boxes_b)
        ]

    def batch_distance(
        self,
        boxes_a: Sequence,
        boxes_b: Sequence,
    ) -> list[float]:
        if len(boxes_a) != len(boxes_b):
            raise ValueError("Box sequences must have equal lengths")

        return [
            self.distance(
                a.x, a.y, a.width, a.height,
                b.x, b.y, b.width, b.height,
            )
            for a, b in zip(boxes_a, boxes_b)
        ]
