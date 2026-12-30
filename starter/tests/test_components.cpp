// Tests for rules G2 and G3 (object pixels and components). Do not change this file.
#include "tinytest.hpp"
#include "trayscan/components.hpp"

using namespace trayscan;

namespace {

Image blank(int w, int h) {
    Image img;
    img.width = w;
    img.height = h;
    img.pixels.assign(static_cast<std::size_t>(w) * h, Rgb{20, 30, 70});
    return img;
}

void dot(Image& img, int x, int y) { img.at(x, y) = Rgb{230, 225, 215}; }

void box(Image& img, int x0, int y0, int w, int h) {
    for (int y = y0; y < y0 + h; ++y)
        for (int x = x0; x < x0 + w; ++x) dot(img, x, y);
}

}  // namespace

TEST(object_threshold_is_240) {
    CHECK(!is_object(Rgb{80, 80, 79}));
    CHECK(is_object(Rgb{80, 80, 80}));
    CHECK(is_object(Rgb{255, 255, 255}));
}

TEST(one_square_is_one_component) {
    Image img = blank(10, 10);
    box(img, 2, 3, 4, 4);
    const Labels lab = label_components(img);
    CHECK_EQ(lab.count, 1);
    CHECK_EQ(lab.at(2, 3), 0);
    CHECK_EQ(lab.at(0, 0), -1);
}

TEST(separate_squares_are_numbered_in_raster_order) {
    Image img = blank(20, 10);
    box(img, 12, 1, 3, 3);  // starts on row 1
    box(img, 1, 4, 3, 3);   // starts on row 4
    const Labels lab = label_components(img);
    CHECK_EQ(lab.count, 2);
    CHECK_EQ(lab.at(12, 1), 0);
    CHECK_EQ(lab.at(1, 4), 1);
}

TEST(pixels_touching_only_at_a_corner_are_one_component) {
    Image img = blank(6, 6);
    dot(img, 1, 1);
    dot(img, 2, 2);
    dot(img, 3, 3);
    const Labels lab = label_components(img);
    CHECK_EQ(lab.count, 1);
}

TEST(a_u_shape_gets_one_id_even_though_it_starts_twice_on_its_first_row) {
    Image img = blank(9, 6);
    box(img, 1, 1, 2, 4);   // left arm
    box(img, 6, 1, 2, 4);   // right arm
    box(img, 1, 4, 7, 1);   // bottom joins them
    box(img, 4, 0, 1, 1);   // separate dot, first in raster order
    const Labels lab = label_components(img);
    CHECK_EQ(lab.count, 2);
    CHECK_EQ(lab.at(4, 0), 0);
    CHECK_EQ(lab.at(1, 1), 1);
    CHECK_EQ(lab.at(7, 1), 1);
}

// This test is last on purpose: if your labelling crashes on big regions,
// the earlier results are already printed.
TEST(a_very_large_region_does_not_crash) {
    Image img = blank(1500, 1500);
    box(img, 0, 0, 1500, 1500);
    const Labels lab = label_components(img);
    CHECK_EQ(lab.count, 1);
    CHECK_EQ(lab.at(1499, 1499), 0);
}

TINYTEST_MAIN
