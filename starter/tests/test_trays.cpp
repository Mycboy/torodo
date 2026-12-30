// End-to-end test on the worked example tray RS-1041. Do not change this file.
#include <fstream>
#include <string>

#include "tinytest.hpp"
#include "trayscan/components.hpp"
#include "trayscan/grade.hpp"
#include "trayscan/image.hpp"
#include "trayscan/measure.hpp"

using namespace trayscan;

TEST(rs_1041_matches_the_worked_example) {
    const std::string dir = TRAYSCAN_DATA_DIR;
    const Image img = read_ppm(dir + "/trays/RS-1041.ppm");
    const auto fields = header_fields(img);
    const double scale = std::stod(fields.at("scale_px_per_mm"));
    const Variety v = load_varieties(dir + "/varieties.csv").at(fields.at("variety"));
    const auto blobs = measure_blobs(img, label_components(img));
    const std::string line = summary_line(fields.at("sample"), v.code, summarise(blobs, v, scale));

    std::ifstream expected_file(dir + "/expected/RS-1041_summary.txt");
    std::string expected;
    std::getline(expected_file, expected);
    if (!expected.empty() && expected.back() == '\r') expected.pop_back();
    CHECK_EQ(line, expected);
}

TINYTEST_MAIN
