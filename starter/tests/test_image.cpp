// Tests for rule G1 (reading PPM photos). Do not change this file.
#include <sstream>
#include <string>

#include "tinytest.hpp"
#include "trayscan/image.hpp"

using namespace trayscan;

namespace {

std::string pixels(int count) {
    std::string out;
    for (int i = 0; i < count; ++i) {
        out += static_cast<char>(10 * i + 1);
        out += static_cast<char>(10 * i + 2);
        out += static_cast<char>(10 * i + 3);
    }
    return out;
}

Image parse(const std::string& text) {
    std::istringstream in(text, std::ios::binary);
    return parse_ppm(in);
}

}  // namespace

TEST(reads_a_header_without_comments) {
    const Image img = parse("P6\n2 1\n255\n" + pixels(2));
    CHECK_EQ(img.width, 2);
    CHECK_EQ(img.height, 1);
    CHECK_EQ(static_cast<int>(img.at(1, 0).r), 11);
    CHECK_EQ(static_cast<int>(img.at(1, 0).b), 13);
}

TEST(reads_a_header_with_comment_lines) {
    const Image img = parse("P6\n# TRAYSCAN-2 sample=T-1 variety=MSR-SL scale_px_per_mm=5.00\n# lab=test\n3 2\n255\n" +
                            pixels(6));
    CHECK_EQ(img.width, 3);
    CHECK_EQ(img.height, 2);
    CHECK_EQ(static_cast<int>(img.at(0, 1).g), 32);
    CHECK_EQ(img.comments.size(), static_cast<std::size_t>(2));
}

TEST(reads_comments_between_any_two_header_tokens) {
    const Image img = parse("P6 # magic\n2 # width\n# a whole comment line\n 1 #height\n255\n" + pixels(2));
    CHECK_EQ(img.width, 2);
    CHECK_EQ(img.height, 1);
    CHECK_EQ(static_cast<int>(img.at(0, 0).r), 1);
}

TEST(pixel_bytes_that_look_like_a_hash_are_still_pixels) {
    // '#' is byte 35. After the header, every byte is pixel data.
    const std::string data = std::string("#\x10\x20") + std::string("\x30#\x40");
    const Image img = parse("P6\n# c\n2 1\n255\n" + data);
    CHECK_EQ(static_cast<int>(img.at(0, 0).r), 35);
    CHECK_EQ(static_cast<int>(img.at(1, 0).g), 35);
}

TEST(header_fields_finds_key_value_words) {
    const Image img = parse("P6\n# TRAYSCAN-2 sample=T-7 variety=SBR-B scale_px_per_mm=5.00\n1 1\n255\n" + pixels(1));
    const auto f = header_fields(img);
    CHECK(f.count("sample") == 1);
    if (f.count("sample") == 1) CHECK_EQ(f.at("sample"), std::string("T-7"));
    if (f.count("scale_px_per_mm") == 1) CHECK_EQ(f.at("scale_px_per_mm"), std::string("5.00"));
}

TEST(rejects_files_that_are_not_p6) {
    CHECK_THROWS(parse("P3\n1 1\n255\n1 2 3\n"));
}

TEST(rejects_short_pixel_data) {
    CHECK_THROWS(parse("P6\n4 4\n255\n" + pixels(3)));
}

TEST(reads_the_kit_tray_photos) {
    for (const char* name : {"RS-1041", "RS-1042", "RS-1043"}) {
        const Image img = read_ppm(std::string(TRAYSCAN_DATA_DIR) + "/trays/" + name + ".ppm");
        CHECK_EQ(img.width, 480);
        CHECK_EQ(img.height, 360);
        const auto f = header_fields(img);
        CHECK(f.count("sample") == 1 && f.at("sample") == name);
        CHECK(f.count("variety") == 1);
    }
}

TINYTEST_MAIN
