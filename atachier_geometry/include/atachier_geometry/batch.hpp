#pragma once

#include "atachier_geometry/box.hpp"

#include <cstddef>

namespace atachier_geometry {

void batch_intersection_area(
    const BoundingBox* boxes_a,
    const BoundingBox* boxes_b,
    double* output,
    std::size_t count
) noexcept;

void batch_overlaps(
    const BoundingBox* boxes_a,
    const BoundingBox* boxes_b,
    bool* output,
    std::size_t count
) noexcept;

void batch_distance(
    const BoundingBox* boxes_a,
    const BoundingBox* boxes_b,
    double* output,
    std::size_t count
) noexcept;

}
