#include "atachier_geometry/c_api.hpp"

#include "atachier_geometry/box.hpp"

#include <cmath>
#include <cstddef>

using atachier_geometry::BoundingBox;

extern "C" {

double atachier_area(
    double x,
    double y,
    double width,
    double height
) {
    BoundingBox box{x, y, width, height};
    return box.area();
}

double atachier_center_sum(
    double x,
    double y,
    double width,
    double height
) {
    BoundingBox box{x, y, width, height};
    return box.x + box.width * 0.5
         + box.y + box.height * 0.5;
}

double atachier_intersection_area(
    double ax,
    double ay,
    double aw,
    double ah,
    double bx,
    double by,
    double bw,
    double bh
) {
    BoundingBox a{ax, ay, aw, ah};
    BoundingBox b{bx, by, bw, bh};

    return atachier_geometry::intersection_area(a, b);
}

bool atachier_overlaps(
    double ax,
    double ay,
    double aw,
    double ah,
    double bx,
    double by,
    double bw,
    double bh
) {
    BoundingBox a{ax, ay, aw, ah};
    BoundingBox b{bx, by, bw, bh};

    return atachier_geometry::overlaps(a, b);
}

bool atachier_contains(
    double outer_x,
    double outer_y,
    double outer_width,
    double outer_height,
    double inner_x,
    double inner_y,
    double inner_width,
    double inner_height
) {
    BoundingBox outer{
        outer_x,
        outer_y,
        outer_width,
        outer_height
    };

    BoundingBox inner{
        inner_x,
        inner_y,
        inner_width,
        inner_height
    };

    return atachier_geometry::contains(outer, inner);
}

double atachier_distance(
    double ax,
    double ay,
    double aw,
    double ah,
    double bx,
    double by,
    double bw,
    double bh
) {
    BoundingBox a{ax, ay, aw, ah};
    BoundingBox b{bx, by, bw, bh};

    return atachier_geometry::distance(a, b);
}

double atachier_union_area(
    double ax,
    double ay,
    double aw,
    double ah,
    double bx,
    double by,
    double bw,
    double bh
) {
    BoundingBox a{ax, ay, aw, ah};
    BoundingBox b{bx, by, bw, bh};

    const auto box = atachier_geometry::union_box(a, b);
    return box.area();
}

/*
 * Existing packed batch API.
 * Keep these separate from the new AVX2 API.
 */

void atachier_batch_intersection_area(
    const double* ax,
    const double* ay,
    const double* aw,
    const double* ah,
    const double* bx,
    const double* by,
    const double* bw,
    const double* bh,
    double* output,
    std::size_t count
) {
    if (!ax || !ay || !aw || !ah ||
        !bx || !by || !bw || !bh ||
        !output) {
        return;
    }

    for (std::size_t i = 0; i < count; ++i) {
        output[i] = atachier_intersection_area(
            ax[i], ay[i], aw[i], ah[i],
            bx[i], by[i], bw[i], bh[i]
        );
    }
}

void atachier_batch_distance(
    const double* ax,
    const double* ay,
    const double* aw,
    const double* ah,
    const double* bx,
    const double* by,
    const double* bw,
    const double* bh,
    double* output,
    std::size_t count
) {
    if (!ax || !ay || !aw || !ah ||
        !bx || !by || !bw || !bh ||
        !output) {
        return;
    }

    for (std::size_t i = 0; i < count; ++i) {
        output[i] = atachier_distance(
            ax[i], ay[i], aw[i], ah[i],
            bx[i], by[i], bw[i], bh[i]
        );
    }
}

}