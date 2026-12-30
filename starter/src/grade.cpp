// grade.cpp - grading rules G5 to G8. Most of this file is still to be written.
#include "trayscan/grade.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>

namespace trayscan {

std::map<std::string, Variety> load_varieties(const std::string& path) {
    std::ifstream file(path);
    if (!file) throw std::runtime_error("cannot open " + path);
    std::map<std::string, Variety> out;
    std::string line;
    std::getline(file, line);  // header: code,name,avg_whole_length_mm,whole_area_mm2
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        std::istringstream row(line);
        Variety v;
        std::string length, area;
        std::getline(row, v.code, ',');
        std::getline(row, v.name, ',');
        std::getline(row, length, ',');
        std::getline(row, area, ',');
        v.avg_whole_length_mm = std::stod(length);
        v.whole_area_mm2 = std::stod(area);
        out[v.code] = v;
    }
    return out;
}

const char* class_name(GrainClass c) {
    switch (c) {
        case GrainClass::Dust: return "dust";
        case GrainClass::Edge: return "edge";
        case GrainClass::Foreign: return "foreign";
        case GrainClass::Discoloured: return "discoloured";
        case GrainClass::Cluster: return "cluster";
        case GrainClass::Whole: return "whole";
        case GrainClass::Broken: return "broken";
    }
    return "?";
}

GrainClass classify(const Blob& b, const Variety& v, double px_per_mm) {
    // TODO (rule G5): check the classes in the order the spec gives.
    (void)b;
    (void)v;
    (void)px_per_mm;
    return GrainClass::Whole;
}

int cluster_estimate(const Blob& b, const Variety& v, double px_per_mm) {
    // TODO (rule G6)
    (void)b;
    (void)v;
    (void)px_per_mm;
    return 0;
}

Summary summarise(const std::vector<Blob>& blobs, const Variety& v, double px_per_mm) {
    // TODO (rule G7)
    (void)blobs;
    (void)v;
    (void)px_per_mm;
    return Summary{};
}

std::string summary_line(const std::string& sample, const std::string& variety_code, const Summary& s) {
    // TODO (rule G8)
    (void)sample;
    (void)variety_code;
    (void)s;
    return "";
}

}  // namespace trayscan
