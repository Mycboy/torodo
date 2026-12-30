// image.cpp - PPM reader. Written quickly for the first lab prototype.
#include "trayscan/image.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>

namespace trayscan {

Image parse_ppm(std::istream& in) {
    std::string magic;
    in >> magic;
    if (magic != "P6") throw std::runtime_error("not a binary PPM (P6) file");

    Image img;
    int maxval = 0;
    in >> img.width >> img.height >> maxval;
    if (!in || img.width <= 0 || img.height <= 0) throw std::runtime_error("bad PPM size");
    if (maxval != 255) throw std::runtime_error("only maxval 255 is supported");

    in.get();  // the single whitespace byte that ends the header

    img.pixels.resize(static_cast<std::size_t>(img.width) * img.height);
    const auto bytes = static_cast<std::streamsize>(img.pixels.size() * sizeof(Rgb));
    in.read(reinterpret_cast<char*>(img.pixels.data()), bytes);
    if (in.gcount() != bytes) throw std::runtime_error("PPM pixel data is too short");
    return img;
}

Image read_ppm(const std::string& path) {
    std::ifstream file(path, std::ios::binary);
    if (!file) throw std::runtime_error("cannot open " + path);
    return parse_ppm(file);
}

std::map<std::string, std::string> header_fields(const Image& img) {
    std::map<std::string, std::string> fields;
    for (const std::string& line : img.comments) {
        std::istringstream words(line);
        std::string word;
        while (words >> word) {
            const auto eq = word.find('=');
            if (eq != std::string::npos && eq > 0) fields[word.substr(0, eq)] = word.substr(eq + 1);
        }
    }
    return fields;
}

}  // namespace trayscan
