#include "history.h"

#include <fstream>
#include <iomanip>
#include <ios>
#include <sstream>

HistoryManager::HistoryManager(const std::string& filePath)
    : filePath_(filePath) {
    load();
}

std::string HistoryManager::formatNumber(double value) {
    if (value == 0.0) {
        value = 0.0;
    }
    std::ostringstream oss;
    oss << std::setprecision(12) << value;
    return oss.str();
}

void HistoryManager::load() {
    entries_.clear();
    std::ifstream inFile(filePath_.c_str());
    if (!inFile.is_open()) {
        return;
    }

    std::string line;
    while (std::getline(inFile, line)) {
        if (!line.empty()) {
            entries_.push_back(line);
        }
    }
}

void HistoryManager::addEntry(const std::string& expression, double result) {
    std::string entry = expression + " = " + formatNumber(result);
    entries_.push_back(entry);

    std::ofstream outFile(filePath_.c_str(), std::ios::app);
    if (outFile.is_open()) {
        outFile << entry << "\n";
    }
}

const std::vector<std::string>& HistoryManager::getEntries() const {
    return entries_;
}

void HistoryManager::clear() {
    entries_.clear();
    std::ofstream outFile(filePath_.c_str(), std::ios::trunc);
}
