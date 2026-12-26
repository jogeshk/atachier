#include "atachier_geometry/c_api.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdlib>

#if (defined(__GNUC__) || defined(__clang__)) && (defined(__i386__) || defined(__x86_64__))
#include <immintrin.h>
#define ATACHIER_AVX2 __attribute__((target("avx2")))
#endif

namespace {

void intersection_scalar(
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
    for (std::size_t i = 0; i < count; ++i) {
        const double ax2 = ax[i] + aw[i];
        const double ay2 = ay[i] + ah[i];
        const double bx2 = bx[i] + bw[i];
        const double by2 = by[i] + bh[i];

        const double width =
            std::max(0.0, std::min(ax2, bx2) - std::max(ax[i], bx[i]));

        const double height =
            std::max(0.0, std::min(ay2, by2) - std::max(ay[i], by[i]));

        output[i] = width * height;
    }
}

void distance_scalar(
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
    for (std::size_t i = 0; i < count; ++i) {
        const double ax2 = ax[i] + aw[i];
        const double ay2 = ay[i] + ah[i];
        const double bx2 = bx[i] + bw[i];
        const double by2 = by[i] + bh[i];

        double dx = 0.0;
        double dy = 0.0;

        if (ax2 < bx[i])
            dx = bx[i] - ax2;
        else if (bx2 < ax[i])
            dx = ax[i] - bx2;

        if (ay2 < by[i])
            dy = by[i] - ay2;
        else if (by2 < ay[i])
            dy = ay[i] - by2;

        output[i] = std::hypot(dx, dy);
    }
}

#if (defined(__GNUC__) || defined(__clang__)) && (defined(__i386__) || defined(__x86_64__))

ATACHIER_AVX2
void intersection_avx2(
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
    std::size_t i = 0;

    const __m256d zero = _mm256_setzero_pd();

    for (; i + 4 <= count; i += 4) {
        const __m256d vax = _mm256_loadu_pd(ax + i);
        const __m256d vay = _mm256_loadu_pd(ay + i);
        const __m256d vaw = _mm256_loadu_pd(aw + i);
        const __m256d vah = _mm256_loadu_pd(ah + i);

        const __m256d vbx = _mm256_loadu_pd(bx + i);
        const __m256d vby = _mm256_loadu_pd(by + i);
        const __m256d vbw = _mm256_loadu_pd(bw + i);
        const __m256d vbh = _mm256_loadu_pd(bh + i);

        const __m256d vax2 = _mm256_add_pd(vax, vaw);
        const __m256d vay2 = _mm256_add_pd(vay, vah);
        const __m256d vbx2 = _mm256_add_pd(vbx, vbw);
        const __m256d vby2 = _mm256_add_pd(vby, vbh);

        const __m256d right = _mm256_min_pd(vax2, vbx2);
        const __m256d left = _mm256_max_pd(vax, vbx);

        const __m256d bottom = _mm256_min_pd(vay2, vby2);
        const __m256d top = _mm256_max_pd(vay, vby);

        const __m256d width =
            _mm256_max_pd(zero, _mm256_sub_pd(right, left));

        const __m256d height =
            _mm256_max_pd(zero, _mm256_sub_pd(bottom, top));

        const __m256d result =
            _mm256_mul_pd(width, height);

        _mm256_storeu_pd(output + i, result);
    }

    for (; i < count; ++i) {
        const double ax2 = ax[i] + aw[i];
        const double ay2 = ay[i] + ah[i];
        const double bx2 = bx[i] + bw[i];
        const double by2 = by[i] + bh[i];

        const double width =
            std::max(0.0, std::min(ax2, bx2) - std::max(ax[i], bx[i]));

        const double height =
            std::max(0.0, std::min(ay2, by2) - std::max(ay[i], by[i]));

        output[i] = width * height;
    }
}

ATACHIER_AVX2
void distance_avx2(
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
    std::size_t i = 0;

    const __m256d zero = _mm256_setzero_pd();

    for (; i + 4 <= count; i += 4) {
        const __m256d vax = _mm256_loadu_pd(ax + i);
        const __m256d vay = _mm256_loadu_pd(ay + i);
        const __m256d vaw = _mm256_loadu_pd(aw + i);
        const __m256d vah = _mm256_loadu_pd(ah + i);

        const __m256d vbx = _mm256_loadu_pd(bx + i);
        const __m256d vby = _mm256_loadu_pd(by + i);
        const __m256d vbw = _mm256_loadu_pd(bw + i);
        const __m256d vbh = _mm256_loadu_pd(bh + i);

        const __m256d vax2 = _mm256_add_pd(vax, vaw);
        const __m256d vay2 = _mm256_add_pd(vay, vah);
        const __m256d vbx2 = _mm256_add_pd(vbx, vbw);
        const __m256d vby2 = _mm256_add_pd(vby, vbh);

        const __m256d dx1 = _mm256_sub_pd(vbx, vax2);
        const __m256d dx2 = _mm256_sub_pd(vax, vbx2);

        const __m256d dy1 = _mm256_sub_pd(vby, vay2);
        const __m256d dy2 = _mm256_sub_pd(vay, vby2);

        const __m256d dx =
            _mm256_max_pd(zero, _mm256_max_pd(dx1, dx2));

        const __m256d dy =
            _mm256_max_pd(zero, _mm256_max_pd(dy1, dy2));

        const __m256d distance_squared =
            _mm256_add_pd(
                _mm256_mul_pd(dx, dx),
                _mm256_mul_pd(dy, dy)
            );

        const __m256d result =
            _mm256_sqrt_pd(distance_squared);

        _mm256_storeu_pd(output + i, result);
    }

    for (; i < count; ++i) {
        const double ax2 = ax[i] + aw[i];
        const double ay2 = ay[i] + ah[i];
        const double bx2 = bx[i] + bw[i];
        const double by2 = by[i] + bh[i];

        double dx = 0.0;
        double dy = 0.0;

        if (ax2 < bx[i])
            dx = bx[i] - ax2;
        else if (bx2 < ax[i])
            dx = ax[i] - bx2;

        if (ay2 < by[i])
            dy = by[i] - ay2;
        else if (by2 < ay[i])
            dy = ay[i] - by2;

        output[i] = std::hypot(dx, dy);
    }
}

#endif

#ifdef ATACHIER_TESTING
#include <cstdlib>
#endif

bool force_scalar_for_tests() noexcept {
#ifdef ATACHIER_TESTING
    const char* value = std::getenv("ATACHIER_FORCE_SCALAR");
    return value != nullptr && value[0] == '1' && value[1] == '\0';
#else
    return false;
#endif
}

} // namespace


extern "C" {

bool atachier_has_avx2() {
#if (defined(__GNUC__) || defined(__clang__)) && (defined(__i386__) || defined(__x86_64__))
    __builtin_cpu_init();
    return __builtin_cpu_supports("avx2") != 0;
#else
    // No AVX2 implementation is compiled by this toolchain.
    return false;
#endif
}

void atachier_batch_intersection_area_avx2_soa(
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

#if (defined(__GNUC__) || defined(__clang__)) && (defined(__i386__) || defined(__x86_64__))
    if (atachier_has_avx2() && !force_scalar_for_tests()) {
        intersection_avx2(
            ax, ay, aw, ah,
            bx, by, bw, bh,
            output, count
        );
        return;
    }
#endif

    intersection_scalar(
        ax, ay, aw, ah,
        bx, by, bw, bh,
        output, count
    );
}


void atachier_batch_distance_avx2_soa(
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

#if (defined(__GNUC__) || defined(__clang__)) && (defined(__i386__) || defined(__x86_64__))
    if (atachier_has_avx2() && !force_scalar_for_tests()) {
        distance_avx2(
            ax, ay, aw, ah,
            bx, by, bw, bh,
            output, count
        );
        return;
    }
#endif

    distance_scalar(
        ax, ay, aw, ah,
        bx, by, bw, bh,
        output, count
    );
}

}