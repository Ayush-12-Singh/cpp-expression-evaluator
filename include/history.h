#ifndef HISTORY_H
#define HISTORY_H

#include <string>
#include <vector>

/**
 * @brief Persists expression evaluation history to a local text file.
 */
class HistoryManager {
public:
    explicit HistoryManager(const std::string& filePath = "history.txt");

    void load();
    void addEntry(const std::string& expression, double result);
    const std::vector<std::string>& getEntries() const;
    void clear();

    static std::string formatNumber(double value);

private:
    std::string filePath_;
    std::vector<std::string> entries_;
};

#endif
