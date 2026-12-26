#pragma once

#include <cstddef>

#if defined(_WIN32) || defined(__CYGWIN__)
    #ifdef ATACHIER_GEOMETRY_EXPORTS
        #define ATACHIER_API __declspec(dllexport)
    #else
        #define ATACHIER_API __declspec(dllimport)
    #endif
#else
    #define ATACHIER_API
#endif

extern "C" {

/* Single-operation geometry API */

ATACHIER_API double atachier_area(
    double x,
    double y,
    double width,
    double height
);

ATACHIER_API double atachier_center_sum(
    double x,
    double y,
    double width,
    double height
);

ATACHIER_API double atachier_intersection_area(
    double ax,
    double ay,
    double aw,
    double ah,
    double bx,
    double by,
    double bw,
    double bh
);

ATACHIER_API bool atachier_overlaps(
    double ax,
    double ay,
    double aw,
    double ah,
    double bx,
    double by,
    double bw,
    double bh
);

ATACHIER_API bool atachier_contains(
    double outer_x,
    double outer_y,
    double outer_width,
    double outer_height,
    double inner_x,
    double inner_y,
    double inner_width,
    double inner_height
);

ATACHIER_API double atachier_distance(
    double ax,
    double ay,
    double aw,
    double ah,
    double bx,
    double by,
    double bw,
    double bh
);

ATACHIER_API double atachier_union_area(
    double ax,
    double ay,
    double aw,
    double ah,
    double bx,
    double by,
    double bw,
    double bh
);


/* Existing packed batch API */

ATACHIER_API void atachier_batch_intersection_area(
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
);

ATACHIER_API void atachier_batch_distance(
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
);


/* Runtime SIMD capability detection (CPU and OS support). */
ATACHIER_API bool atachier_has_avx2();

/* New AVX2 SoA API */

ATACHIER_API void atachier_batch_intersection_area_avx2_soa(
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
);

ATACHIER_API void atachier_batch_distance_avx2_soa(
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
);

}