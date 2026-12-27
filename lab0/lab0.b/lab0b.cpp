#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <list>
#include <algorithm>
#include <cctype>
#include <iomanip>

class Input {
private:
    std::map<std::string, int> wordFrequencies;
    int totalWords;

    static bool isAsciiAlnum(unsigned char c) {
        return std::isalnum(c) != 0;
    }

    static bool isRussianUtf8(unsigned char b1, unsigned char b2) {
        if (b1 == 0xD0) {
            return b2 == 0x81 || (b2 >= 0x90 && b2 <= 0xBF);
        }
        if (b1 == 0xD1) {
            return (b2 >= 0x80 && b2 <= 0x8F) || b2 == 0x91;
        }
        return false;
    }

    void addWord(std::string& currentWord) {
        if (!currentWord.empty()) {
            wordFrequencies[currentWord]++;
            totalWords++;
            currentWord.clear();
        }
    }

    void parseLine(const std::string& line) {
        std::string currentWord;
        for (size_t i = 0; i < line.size(); ++i) {
            unsigned char c = static_cast<unsigned char>(line[i]);

            if (isAsciiAlnum(c)) {
                currentWord += line[i];
            } else if (i + 1 < line.size() &&
                       isRussianUtf8(c, static_cast<unsigned char>(line[i + 1]))) {
                currentWord += line[i];
                currentWord += line[i + 1];
                ++i;
            } else {
                addWord(currentWord);
            }
        }
        addWord(currentWord);
    }

public:
    Input() : totalWords(0) {}

    bool processInputFile(const std::string& inputFileName) {
        std::ifstream inputFile(inputFileName);
        if (!inputFile.is_open()) {
            std::cerr << "Ошибка: Не удалось открыть входной файл " << inputFileName << "\n";
            return false;
        }

        std::string line;
        while (std::getline(inputFile, line)) {
            parseLine(line);
        }
        return true;
    }

    const std::map<std::string, int>& getWordFrequencies() const {
        return wordFrequencies;
    }

    int getTotalWords() const {
        return totalWords;
    }
};

class Writer {
public:
    bool exportToCSV(const std::string& outputFileName,
                     const std::map<std::string, int>& wordFrequencies,
                     int totalWords) const {
        std::ofstream outputFile(outputFileName);
        if (!outputFile.is_open()) {
            std::cerr << "Ошибка: Не удалось открыть файл для записи " << outputFileName << "\n";
            return false;
        }

        std::list<std::pair<const std::string*, int>> sortedWords;
        for (const auto& entry : wordFrequencies) {
            sortedWords.emplace_back(&entry.first, entry.second);
        }

        sortedWords.sort([](const std::pair<const std::string*, int>& a,
                            const std::pair<const std::string*, int>& b) {
            return a.second > b.second;
        });

        outputFile << "\xEF\xBB\xBF";
        outputFile << "Слово,Частота,Частота (%)\n";

        for (const auto& pair : sortedWords) {
            double percentage = 0.0;
            if (totalWords > 0) {
                percentage = (static_cast<double>(pair.second) / totalWords) * 100.0;
            }

            outputFile << *pair.first << ","
                       << pair.second << ","
                       << std::fixed << std::setprecision(2) << percentage << "%\n";
        }
        return true;
    }
};

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cout << "Использование: " << argv[0] << " input.txt output.csv\n";
        return 1;
    }

    std::string inputFileName = argv[1];
    std::string outputFileName = argv[2];

    Input input;
    if (!input.processInputFile(inputFileName)) {
        return 1;
    }

    Writer writer;
    if (!writer.exportToCSV(outputFileName, input.getWordFrequencies(), input.getTotalWords())) {
        return 1;
    }

    std::cout << "Обработка успешно завершена.\n";
    return 0;
}