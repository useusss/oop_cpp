#pragma once

#include <cstddef>
#include <istream>
#include <iterator>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

template <typename T>
bool fromString(const std::string& str, T& value) {
    std::istringstream stream(str);
    if (!(stream >> value)) {
        return false;
    }
    stream >> std::ws;
    return stream.eof();
}

inline bool fromString(const std::string& str, std::string& value) {
    value = str;
    return true;
}

template <typename Ch, typename Tr, typename... Args>
std::basic_ostream<Ch, Tr>& operator<<(std::basic_ostream<Ch, Tr>& os, const std::tuple<Args...>& t) {
    os << '(';
    std::apply([&os](const auto&... args) {
        std::size_t index = 0;
        ((os << (index++ == 0 ? "" : ", ") << args), ...);
    }, t);
    return os << ')';
}

struct CSVConfig {
    char row_delim = '\n';
    char col_delim = ',';
    char quote_char = '"';
};

struct CSVError final : std::runtime_error {
    CSVError(const std::string& msg, std::size_t line, std::size_t column)
        : std::runtime_error("line " + std::to_string(line) +
                             ", column " + std::to_string(column) + ": " + msg) {}
};

template <typename... Args>
class CSVParser {
    std::istream& in_;
    CSVConfig config_;
    std::size_t line_ = 0;
    std::size_t row_line_ = 0;
    std::vector<std::string> cells_buffer_;

    template <std::size_t Index = 0>
    void fillTuple(const std::vector<std::string>& cells, std::tuple<Args...>& row) const {
        if constexpr (Index < sizeof...(Args)) {
            if (!fromString(cells[Index], std::get<Index>(row))) {
                throw CSVError("Failed to parse cell value", row_line_, Index + 1);
            }
            fillTuple<Index + 1>(cells, row);
        }
    }

    bool readCells(std::vector<std::string>& cells) {
        cells.clear();

        std::string cell;
        bool in_quotes = false;
        bool read_any = false;
        char c;

        row_line_ = line_ + 1;

        while (in_.get(c)) {
            read_any = true;

            if (c == config_.row_delim) {
                ++line_;
            }

            if (c == config_.quote_char) {
                if (in_quotes && in_.peek() == config_.quote_char) {
                    in_.get(c);
                    cell.push_back(c);
                } else {
                    in_quotes = !in_quotes;
                }
            } else if (config_.row_delim == '\n' && c == '\r' && !in_quotes && in_.peek() == '\n') {
                continue;
            } else if (c == config_.col_delim && !in_quotes) {
                cells.push_back(std::move(cell));
                cell.clear();
            } else if (c == config_.row_delim && !in_quotes) {
                cells.push_back(std::move(cell));
                return true;
            } else {
                cell.push_back(c);
            }
        }

        if (in_quotes) {
            throw CSVError("Unclosed quote", row_line_, cells.size() + 1);
        }
        if (!read_any) {
            return false;
        }

        cells.push_back(std::move(cell));
        return true;
    }

public:
    class Iterator {
        CSVParser* parser_ = nullptr;
        std::tuple<Args...> row_;

    public:
        using iterator_category = std::input_iterator_tag;
        using value_type = std::tuple<Args...>;
        using difference_type = std::ptrdiff_t;
        using pointer = const std::tuple<Args...>*;
        using reference = const std::tuple<Args...>&;

        Iterator() = default;
        explicit Iterator(CSVParser* parser) : parser_(parser) {
            ++(*this);
        }

        reference operator*() const { return row_; }
        pointer operator->() const { return &row_; }

        Iterator& operator++() {
            if (parser_ != nullptr && !parser_->readRow(row_)) {
                parser_ = nullptr;
            }
            return *this;
        }

        Iterator operator++(int) {
            Iterator old = *this;
            ++(*this);
            return old;
        }

        bool operator==(const Iterator& other) const { return parser_ == other.parser_; }
        bool operator!=(const Iterator& other) const { return !(*this == other); }
    };

    explicit CSVParser(std::istream& in, std::size_t skip = 0, const CSVConfig& config = CSVConfig())
        : in_(in), config_(config) {
        cells_buffer_.reserve(sizeof...(Args));
        for (std::size_t i = 0; i < skip; ++i) {
            if (!readCells(cells_buffer_)) {
                break;
            }
        }
    }

    Iterator begin() { return Iterator(this); }
    Iterator end() { return Iterator(); }

    bool readRow(std::tuple<Args...>& row) {
        if (!readCells(cells_buffer_)) {
            return false;
        }
        if (sizeof...(Args) != cells_buffer_.size()) {
            throw CSVError(
                "Wrong number of columns: expected " + std::to_string(sizeof...(Args)) +
                ", got " + std::to_string(cells_buffer_.size()),
                row_line_,
                cells_buffer_.size()
            );
        }

        fillTuple(cells_buffer_, row);
        return true;
    }
};