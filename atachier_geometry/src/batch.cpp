#include "atachier_geometry/batch.hpp"

namespace atachier_geometry {

void batch_intersection_area(
    const BoundingBox* boxes_a,
    const BoundingBox* boxes_b,
    double* output,
    std::size_t count
) noexcept {
    for (std::size_t i = 0; i < count; ++i) {
        output[i] = intersection_area(boxes_a[i], boxes_b[i]);
    }
}

void batch_overlaps(
    const BoundingBox* boxes_a,
    const BoundingBox* boxes_b,
    bool* output,
    std::size_t count
) noexcept {
    for (std::size_t i = 0; i < count; ++i) {
        output[i] = overlaps(boxes_a[i], boxes_b[i]);
    }
}

void batch_distance(
    const BoundingBox* boxes_a,
    const BoundingBox* boxes_b,
    double* output,
    std::size_t count
) noexcept {
    for (std::size_t i = 0; i < count; ++i) {
        output[i] = distance(boxes_a[i], boxes_b[i]);
    }
}

}
