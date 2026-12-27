#include "csv_parser.h"

#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

class RGB {
    int r_ = 0;
    int g_ = 0;
    int b_ = 0;

public:
    RGB() = default;
    RGB(int r, int g, int b) : r_(r), g_(g), b_(b) {}

    int r() const { return r_; }
    int g() const { return g_; }
    int b() const { return b_; }

    bool operator==(const RGB& other) const {
        return r_ == other.r_ && g_ == other.g_ && b_ == other.b_;
    }

    friend std::istream& operator>>(std::istream& in, RGB& c) {
        int r, g, b;
        if (!(in >> r >> g >> b)) {
            return in;
        }
        if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
            in.setstate(std::ios::failbit);
            return in;
        }
        c.r_ = r;
        c.g_ = g;
        c.b_ = b;
        return in;
    }

    friend std::ostream& operator<<(std::ostream& out, const RGB& c) {
        return out << "RGB(" << c.r_ << ", " << c.g_ << ", " << c.b_ << ')';
    }
};

int main(int argc, char** argv) {
    try {
        const std::string path = argc > 1 ? argv[1] : "examples/test.csv";
        std::ifstream file(path);
        if (!file.is_open()) {
            std::cerr << "Failed to open file: " << path << '\n';
            return 1;
        }

        CSVParser<int, std::string, RGB> parser(file);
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