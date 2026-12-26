#include "atachier_geometry/box.hpp"

#include <algorithm>
#include <cmath>

namespace atachier_geometry {

double intersection_area(
    const BoundingBox& a,
    const BoundingBox& b
) noexcept {
    const double width =
        std::max(
            0.0,
            std::min(a.x2(), b.x2()) -
            std::max(a.x, b.x)
        );

    const double height =
        std::max(
            0.0,
            std::min(a.y2(), b.y2()) -
            std::max(a.y, b.y)
        );

    return width * height;
}

bool overlaps(
    const BoundingBox& a,
    const BoundingBox& b
) noexcept {
    const double width =
        std::min(a.x2(), b.x2()) -
        std::max(a.x, b.x);

    const double height =
        std::min(a.y2(), b.y2()) -
        std::max(a.y, b.y);

    return width > 0.0 && height > 0.0;
}

bool contains(
    const BoundingBox& outer,
    const BoundingBox& inner
) noexcept {
    return (
        inner.x >= outer.x &&
        inner.y >= outer.y &&
        inner.x2() <= outer.x2() &&
        inner.y2() <= outer.y2()
    );
}

double distance(
    const BoundingBox& a,
    const BoundingBox& b
) noexcept {
    double dx = 0.0;
    double dy = 0.0;

    if (a.x2() < b.x) {
        dx = b.x - a.x2();
    } else if (b.x2() < a.x) {
        dx = a.x - b.x2();
    }

    if (a.y2() < b.y) {
        dy = b.y - a.y2();
    } else if (b.y2() < a.y) {
        dy = a.y - b.y2();
    }

    return std::hypot(dx, dy);
}

BoundingBox intersection(
    const BoundingBox& a,
    const BoundingBox& b
) noexcept {
    const double left = std::max(a.x, b.x);
    const double top = std::max(a.y, b.y);
    const double right = std::min(a.x2(), b.x2());
    const double bottom = std::min(a.y2(), b.y2());

    return {
        left,
        top,
        std::max(0.0, right - left),
        std::max(0.0, bottom - top)
    };
}

BoundingBox union_box(
    const BoundingBox& a,
    const BoundingBox& b
) noexcept {
    const double left = std::min(a.x, b.x);
    const double top = std::min(a.y, b.y);
    const double right = std::max(a.x2(), b.x2());
    const double bottom = std::max(a.y2(), b.y2());

    return {
        left,
        top,
        right - left,
        bottom - top
    };
}

}
