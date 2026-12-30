// cli.cpp - command-line tool. This file is complete.
//
//   trayscan <photo.ppm> <varieties.csv> <output-folder>
//
// Writes <output-folder>/<sample>_objects.csv and <output-folder>/<sample>_summary.txt
// and prints the summary line.
#include <cstdio>
#include <exception>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

#include "trayscan/components.hpp"
#include "trayscan/grade.hpp"
#include "trayscan/image.hpp"
#include "trayscan/measure.hpp"

using namespace trayscan;

namespace {

std::string field_or_throw(const std::map<std::string, std::string>& fields, const std::string& key) {
    const auto it = fields.find(key);
    if (it == fields.end()) throw std::runtime_error("photo header has no " + key + "=...");
    return it->second;
}

}  // namespace

int main(int argc, char** argv) {
    if (argc != 4) {
        std::cerr << "usage: trayscan <photo.ppm> <varieties.csv> <output-folder>\n";
        return 2;
    }
    try {
        const Image img = read_ppm(argv[1]);
        const auto fields = header_fields(img);
        const std::string sample = field_or_throw(fields, "sample");
        const std::string variety_code = field_or_throw(fields, "variety");
        const double px_per_mm = std::stod(field_or_throw(fields, "scale_px_per_mm"));

        const auto varieties = load_varieties(argv[2]);
        const auto vit = varieties.find(variety_code);
        if (vit == varieties.end()) throw std::runtime_error("unknown variety " + variety_code);
        const Variety& variety = vit->second;

        const Labels labels = label_components(img);
        const std::vector<Blob> blobs = measure_blobs(img, labels);

        const std::filesystem::path out_dir(argv[3]);
        std::filesystem::create_directories(out_dir);

        std::ofstream objects(out_dir / (sample + "_objects.csv"), std::ios::binary);
        objects << "id,cx,cy,area_px,length_mm,width_mm,mean_r,mean_g,mean_b,class\n";
        char row[256];
        for (const Blob& b : blobs) {
            std::snprintf(row, sizeof row, "%d,%.1f,%.1f,%d,%.2f,%.2f,%.1f,%.1f,%.1f,%s\n", b.id, b.cx, b.cy,
                          b.area, b.length_px / px_per_mm, b.width_px / px_per_mm, b.mean_r, b.mean_g, b.mean_b,
                          class_name(classify(b, variety, px_per_mm)));
            objects << row;
        }

        const Summary summary = summarise(blobs, variety, px_per_mm);
        const std::string line = summary_line(sample, variety.code, summary);
        std::ofstream(out_dir / (sample + "_summary.txt"), std::ios::binary) << line << "\n";
        std::cout << line << "\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "trayscan: " << e.what() << "\n";
        return 1;
    }
}
