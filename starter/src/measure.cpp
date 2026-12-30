// measure.cpp - per-component measurements.
#include "trayscan/measure.hpp"

#include <algorithm>
#include <cstdint>

namespace trayscan {

namespace {

struct Accumulator {
    int area = 0;
    long long sum_x = 0;
    long long sum_y = 0;
    std::uint16_t sum_r = 0;
    std::uint16_t sum_g = 0;
    std::uint16_t sum_b = 0;
    int min_x = 1 << 30, max_x = -1;
    int min_y = 1 << 30, max_y = -1;
    bool border = false;
};

}  // namespace

std::vector<Blob> measure_blobs(const Image& img, const Labels& labels) {
    std::vector<Accumulator> acc(static_cast<std::size_t>(labels.count));

    for (int y = 0; y < img.height; ++y) {
        for (int x = 0; x < img.width; ++x) {
            const int id = labels.at(x, y);
            if (id < 0) continue;
            Accumulator& a = acc[static_cast<std::size_t>(id)];
            const Rgb& p = img.at(x, y);
            a.area += 1;
            a.sum_x += x;
            a.sum_y += y;
            a.sum_r += p.r;
            a.sum_g += p.g;
            a.sum_b += p.b;
            a.min_x = std::min(a.min_x, x);
            a.max_x = std::max(a.max_x, x);
            a.min_y = std::min(a.min_y, y);
            a.max_y = std::max(a.max_y, y);
            if (x == 0 || y == 0 || x == img.width - 1 || y == img.height - 1) a.border = true;
        }
    }

    std::vector<Blob> blobs;
    blobs.reserve(acc.size());
    for (std::size_t i = 0; i < acc.size(); ++i) {
        const Accumulator& a = acc[i];
        Blob b;
        b.id = static_cast<int>(i);
        b.area = a.area;
        b.cx = static_cast<double>(a.sum_x) / a.area;
        b.cy = static_cast<double>(a.sum_y) / a.area;
        b.mean_r = static_cast<double>(a.sum_r) / a.area;
        b.mean_g = static_cast<double>(a.sum_g) / a.area;
        b.mean_b = static_cast<double>(a.sum_b) / a.area;
        // Quick version: use the bounding box for now.
        const int box_w = a.max_x - a.min_x + 1;
        const int box_h = a.max_y - a.min_y + 1;
        b.length_px = std::max(box_w, box_h);
        b.width_px = std::min(box_w, box_h);
        b.touches_border = a.border;
        blobs.push_back(b);
    }
    return blobs;
}

}  // namespace trayscan
