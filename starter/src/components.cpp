// components.cpp - connected-component labelling.
#include "trayscan/components.hpp"

namespace trayscan {

bool is_object(const Rgb& p) {
    return static_cast<int>(p.r) + static_cast<int>(p.g) + static_cast<int>(p.b) >= 240;
}

namespace {

void fill(const Image& img, Labels& labels, int x, int y, int id) {
    if (x < 0 || y < 0 || x >= img.width || y >= img.height) return;
    int& cell = labels.id[static_cast<std::size_t>(y) * img.width + x];
    if (cell != -1 || !is_object(img.at(x, y))) return;
    cell = id;
    fill(img, labels, x + 1, y, id);
    fill(img, labels, x - 1, y, id);
    fill(img, labels, x, y + 1, id);
    fill(img, labels, x, y - 1, id);
}

}  // namespace

Labels label_components(const Image& img) {
    Labels labels;
    labels.width = img.width;
    labels.height = img.height;
    labels.id.assign(static_cast<std::size_t>(img.width) * img.height, -1);

    for (int y = 0; y < img.height; ++y) {
        for (int x = 0; x < img.width; ++x) {
            if (labels.at(x, y) == -1 && is_object(img.at(x, y))) {
                fill(img, labels, x, y, labels.count);
                ++labels.count;
            }
        }
    }
    return labels;
}

}  // namespace trayscan
