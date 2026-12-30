#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <vector>

struct GrainObject {
    double length;
    double width;
    std::string cls;
};

int main(int argc, char* argv[]) {
    const std::string csv_path = (argc > 1)
        ? argv[1]
        : "starter/data/expected/RS-1041_objects.csv";

    std::ifstream file(csv_path);
    if (!file) {
        std::cerr << "Error: could not open " << csv_path << '\n';
        return 1;
    }

    std::vector<GrainObject> objects;
    std::string line;
    bool first_line = true;

    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            continue;
        }
        if (first_line) {
            first_line = false;
            continue; // skip CSV header
        }

        std::stringstream ss(line);
        std::string field;
        std::vector<std::string> cols;
        while (std::getline(ss, field, ',')) {
            cols.push_back(field);
        }

        if (cols.size() < 10) {
            continue;
        }

        GrainObject obj;
        obj.length = std::stod(cols[4]);
        obj.width = std::stod(cols[5]);
        obj.cls = cols[9];
        objects.push_back(obj);
    }

    std::map<std::string, int> class_counts;
    double min_whole_len = std::numeric_limits<double>::max();
    double max_whole_len = 0.0;
    double sum_whole_len = 0.0;
    int whole_count_check = 0;

    for (const auto& obj : objects) {
        class_counts[obj.cls]++;
        if (obj.cls == "whole") {
            min_whole_len = std::min(min_whole_len, obj.length);
            max_whole_len = std::max(max_whole_len, obj.length);
            sum_whole_len += obj.length;
            whole_count_check++;
        }
    }

    const int whole = class_counts["whole"];
    const int broken = class_counts["broken"];
    const double broken_pct = (whole + broken > 0)
        ? (100.0 * broken / (whole + broken))
        : 0.0;

    std::cout << "Total objects: " << objects.size() << '\n';
    std::cout << "Class counts:\n";
    for (const auto& kv : class_counts) {
        std::cout << "  " << kv.first << ": " << kv.second << '\n';
    }

    std::cout << std::fixed << std::setprecision(1);
    std::cout << "Broken percentage: " << broken_pct << "%\n";

    if (whole_count_check > 0) {
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "Whole grain length (mm):\n";
        std::cout << "  Shortest: " << min_whole_len << '\n';
        std::cout << "  Longest:  " << max_whole_len << '\n';
        std::cout << "  Average:  " << (sum_whole_len / whole_count_check) << '\n';
    }

    return 0;
}
