#include "csv_parser.h"

#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

struct Point {
    int x_ = 0;
    int y_ = 0;

    Point() = default;
    Point(int a, int b) : x_(a), y_(b) {}
};

std::istream& operator>>(std::istream& in, Point& p) {
    return in >> p.x_ >> p.y_;
}

std::ostream& operator<<(std::ostream& out, const Point& p) {
    return out << '[' << p.x_ << ',' << p.y_ << ']';
}

int main(int argc, char** argv) {
    try {
        const std::string path = argc > 1 ? argv[1] : "examples/test.csv";
        std::ifstream file(path);
        if (!file.is_open()) {
            std::cerr << "Failed to open file: " << path << '\n';
            return 1;
        }

        CSVParser<int, std::string, Point> parser(file);
        for (const auto& row : parser) {
            std::cout << row << '\n';
        }
    } catch (const CSVError& e) {
        std::cerr << "CSV error: " << e.what() << '\n';
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Unexpected error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}