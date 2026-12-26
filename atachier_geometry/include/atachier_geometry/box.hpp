#pragma once

namespace atachier_geometry {

struct BoundingBox {
    double x;
    double y;
    double width;
    double height;

    double x2() const noexcept {
        return x + width;
    }

    double y2() const noexcept {
        return y + height;
    }

    double area() const noexcept {
        return width * height;
    }
};

double intersection_area(
    const BoundingBox& a,
    const BoundingBox& b
) noexcept;

bool overlaps(
    const BoundingBox& a,
    const BoundingBox& b
) noexcept;

bool contains(
    const BoundingBox& outer,
    const BoundingBox& inner
) noexcept;

double distance(
    const BoundingBox& a,
    const BoundingBox& b
) noexcept;

BoundingBox intersection(
    const BoundingBox& a,
    const BoundingBox& b
) noexcept;

BoundingBox union_box(
    const BoundingBox& a,
    const BoundingBox& b
) noexcept;

}