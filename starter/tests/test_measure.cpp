// Tests for rule G4 (measurements). Do not change this file.
#include <cmath>

#include "tinytest.hpp"
#include "trayscan/components.hpp"
#include "trayscan/measure.hpp"

using namespace trayscan;

namespace {

Image blank(int w, int h) {
    Image img;
    img.width = w;
    img.height = h;
    img.pixels.assign(static_cast<std::size_t>(w) * h, Rgb{20, 30, 70});
    return img;
}

void box(Image& img, int x0, int y0, int w, int h, Rgb c) {
    for (int y = y0; y < y0 + h; ++y)
        for (int x = x0; x < x0 + w; ++x) img.at(x, y) = c;
}

std::vector<Blob> run(const Image& img) { return measure_blobs(img, label_components(img)); }

}  // namespace

TEST(area_and_centroid_of_a_rectangle) {
    Image img = blank(40, 40);
    box(img, 10, 20, 4, 3, Rgb{200, 200, 200});
    const auto blobs = run(img);
    CHECK_EQ(blobs.size(), static_cast<std::size_t>(1));
    CHECK_EQ(blobs[0].area, 12);
    CHECK_NEAR(blobs[0].cx, 11.5, 1e-9);
    CHECK_NEAR(blobs[0].cy, 21.0, 1e-9);
    CHECK(!blobs[0].touches_border);
}

TEST(mean_colour_of_a_large_blob) {
    Image img = blank(60, 60);
    box(img, 5, 5, 30, 20, Rgb{250, 240, 230});  // 600 pixels
    const auto blobs = run(img);
    CHECK_EQ(blobs[0].area, 600);
    CHECK_NEAR(blobs[0].mean_r, 250.0, 1e-9);
    CHECK_NEAR(blobs[0].mean_g, 240.0, 1e-9);
    CHECK_NEAR(blobs[0].mean_b, 230.0, 1e-9);
}

TEST(length_and_width_use_second_moments) {
    // A 40 x 4 bar. Variance of x over 40 columns is (40*40 - 1) / 12.
    Image img = blank(60, 20);
    box(img, 5, 5, 40, 4, Rgb{220, 220, 220});
    const auto blobs = run(img);
    CHECK_NEAR(blobs[0].length_px, 4.0 * std::sqrt((40.0 * 40.0 - 1.0) / 12.0), 1e-9);
    CHECK_NEAR(blobs[0].width_px, 4.0 * std::sqrt((4.0 * 4.0 - 1.0) / 12.0), 1e-9);
}

TEST(a_rotated_bar_is_as_long_as_a_straight_one) {
    // The same bar drawn at 45 degrees: three pixels thick along the diagonal.
    Image straight = blank(80, 80);
    box(straight, 10, 10, 40, 3, Rgb{220, 220, 220});
    Image rotated = blank(80, 80);
    for (int i = 0; i < 40; ++i) {
        rotated.at(10 + i, 10 + i) = Rgb{220, 220, 220};
        rotated.at(11 + i, 10 + i) = Rgb{220, 220, 220};
        rotated.at(10 + i, 11 + i) = Rgb{220, 220, 220};
    }
    const double a = run(straight)[0].length_px;
    const double b = run(rotated)[0].length_px;
    CHECK(b > a);  // the diagonal bar is sqrt(2) times longer along its axis
    CHECK_NEAR(b / a, std::sqrt(2.0), 0.03);
}

TEST(width_of_a_square_equals_its_length) {
    Image img = blank(30, 30);
    box(img, 5, 5, 10, 10, Rgb{220, 220, 220});
    const auto blobs = run(img);
    CHECK_NEAR(blobs[0].length_px, blobs[0].width_px, 1e-9);
}

TEST(touches_border_is_set_for_every_edge) {
    Image img = blank(30, 30);
    box(img, 0, 10, 3, 3, Rgb{220, 220, 220});
    box(img, 27, 20, 3, 3, Rgb{220, 220, 220});
    box(img, 10, 0, 3, 3, Rgb{220, 220, 220});
    box(img, 20, 27, 3, 3, Rgb{220, 220, 220});
    box(img, 14, 14, 3, 3, Rgb{220, 220, 220});
    const auto blobs = run(img);
    CHECK_EQ(blobs.size(), static_cast<std::size_t>(5));
    int on_border = 0;
    for (const Blob& b : blobs) on_border += b.touches_border ? 1 : 0;
    CHECK_EQ(on_border, 4);
}

TINYTEST_MAIN
