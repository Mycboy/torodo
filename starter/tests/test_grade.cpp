// Tests for rules G5 to G8 (grading). Do not change this file.
#include <string>
#include <vector>

#include "tinytest.hpp"
#include "trayscan/grade.hpp"

using namespace trayscan;

namespace {

const double kScale = 5.0;  // px per mm

Variety slender() {
    Variety v;
    v.code = "MSR-SL";
    v.name = "test";
    v.avg_whole_length_mm = 5.6;  // broken limit 0.75 * 5.6 = 4.2 mm
    v.whole_area_mm2 = 8.4;       // cluster limit 1.8 * 8.4 = 15.12 mm2 = 378 px
    return v;
}

// A normal white grain: 200 px, 5.0 mm long.
Blob grain() {
    Blob b;
    b.area = 200;
    b.mean_r = 225;
    b.mean_g = 221;
    b.mean_b = 208;
    b.length_px = 5.0 * kScale;
    b.width_px = 1.9 * kScale;
    return b;
}

std::string cls(const Blob& b) { return class_name(classify(b, slender(), kScale)); }

}  // namespace

TEST(white_grain_long_enough_is_whole) {
    CHECK_EQ(cls(grain()), std::string("whole"));
}

TEST(short_grain_is_broken) {
    Blob b = grain();
    b.length_px = 4.1 * kScale;
    CHECK_EQ(cls(b), std::string("broken"));
    b.length_px = 4.3 * kScale;
    CHECK_EQ(cls(b), std::string("whole"));
}

TEST(tiny_objects_are_dust) {
    Blob b = grain();
    b.area = 14;
    CHECK_EQ(cls(b), std::string("dust"));
    b.area = 15;
    CHECK(cls(b) != std::string("dust"));
}

TEST(dust_wins_over_edge_and_edge_wins_over_everything_else) {
    Blob b = grain();
    b.area = 10;
    b.touches_border = true;
    CHECK_EQ(cls(b), std::string("dust"));
    b.area = 900;
    b.mean_r = b.mean_g = b.mean_b = 90;
    CHECK_EQ(cls(b), std::string("edge"));
}

TEST(dark_objects_are_foreign) {
    Blob b = grain();
    b.mean_r = 150;
    b.mean_g = 140;
    b.mean_b = 120;  // average 136.7
    CHECK_EQ(cls(b), std::string("foreign"));
}

TEST(foreign_wins_over_discoloured_and_cluster) {
    Blob b = grain();
    b.mean_r = 180;
    b.mean_g = 135;
    b.mean_b = 70;  // dark and very yellow, like unhusked paddy
    b.area = 450;   // also big enough to be a cluster
    CHECK_EQ(cls(b), std::string("foreign"));
}

TEST(yellow_grains_are_discoloured_from_45) {
    Blob b = grain();
    b.mean_r = 220;
    b.mean_b = 175;  // r - b = 45
    CHECK_EQ(cls(b), std::string("discoloured"));
    b.mean_b = 176;  // r - b = 44
    CHECK_EQ(cls(b), std::string("whole"));
}

TEST(big_white_objects_are_clusters) {
    Blob b = grain();
    b.area = 380;  // 15.2 mm2 > 15.12
    CHECK_EQ(cls(b), std::string("cluster"));
    b.area = 376;  // 15.04 mm2
    CHECK_EQ(cls(b), std::string("whole"));
}

TEST(cluster_estimate_rounds_area_ratio_and_is_at_least_two) {
    Blob b = grain();
    b.area = static_cast<int>(2.4 * 8.4 * 25);  // ratio 2.4 -> 2
    CHECK_EQ(cluster_estimate(b, slender(), kScale), 2);
    b.area = static_cast<int>(2.6 * 8.4 * 25) + 1;  // ratio just over 2.6 -> 3
    CHECK_EQ(cluster_estimate(b, slender(), kScale), 3);
    b.area = 380;  // ratio 1.81 -> rounds to 2
    CHECK_EQ(cluster_estimate(b, slender(), kScale), 2);
}

TEST(summarise_counts_every_blob_once) {
    std::vector<Blob> blobs;
    Blob w = grain();
    blobs.push_back(w);
    blobs.push_back(w);
    blobs.push_back(w);
    Blob br = grain();
    br.length_px = 3.0 * kScale;
    blobs.push_back(br);
    Blob d = grain();
    d.area = 5;
    blobs.push_back(d);
    Blob c = grain();
    c.area = static_cast<int>(3.1 * 8.4 * 25);
    blobs.push_back(c);
    const Summary s = summarise(blobs, slender(), kScale);
    CHECK_EQ(s.whole, 3);
    CHECK_EQ(s.broken, 1);
    CHECK_EQ(s.dust, 1);
    CHECK_EQ(s.clusters, 1);
    CHECK_EQ(s.cluster_grains, 3);
    CHECK_NEAR(s.broken_pct, 25.0, 1e-9);
}

TEST(broken_pct_is_zero_when_there_are_no_kernels) {
    std::vector<Blob> blobs;
    Blob d = grain();
    d.area = 3;
    blobs.push_back(d);
    const Summary s = summarise(blobs, slender(), kScale);
    CHECK_NEAR(s.broken_pct, 0.0, 1e-12);
}

TEST(summary_line_has_the_exact_format) {
    Summary s;
    s.whole = 80;
    s.broken = 21;
    s.broken_pct = 100.0 * 21 / 101;
    s.discoloured = 6;
    s.foreign = 2;
    s.clusters = 3;
    s.cluster_grains = 7;
    s.dust = 8;
    s.edge = 5;
    CHECK_EQ(summary_line("RS-9", "MSR-SL", s),
             std::string("sample=RS-9 variety=MSR-SL whole=80 broken=21 broken_pct=20.8 discoloured=6 foreign=2 "
                         "clusters=3 cluster_grains=7 dust=8 edge=5"));
}

TINYTEST_MAIN
