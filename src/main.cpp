#include <algorithm>
#include <cctype>
#include <exception>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "evaluator.h"
#include "history.h"

namespace {

std::string trim(const std::string& text) {
    std::size_t start = 0;
    while (start < text.size() &&
           std::isspace(static_cast<unsigned char>(text[start]))) {
        ++start;
    }
    std::size_t end = text.size();
    while (end > start &&
           std::isspace(static_cast<unsigned char>(text[end - 1]))) {
        --end;
    }
    return text.substr(start, end - start);
}

void printHelp() {
    std::cout << "\n--- Help ---\n";
    std::cout << "Operators:  +  -  *  /  %  ^  (with unary +/- and parentheses)\n";
    std::cout << "Functions:  sin(x), cos(x), tan(x), sqrt(x), log(x), ln(x),\n";
    std::cout << "            log10(x), abs(x), exp(x), floor(x), ceil(x)\n";
    std::cout << "Constants:  pi, e\n";
    std::cout << "Variables:  x = 5 + 2   |   ans (last evaluated result)\n";
    std::cout << "Commands:   history     Show saved calculations\n";
    std::cout << "            vars        Show current variables and ans\n";
    std::cout << "            clear       Clear calculation history\n";
    std::cout << "            clear vars  Clear all user variables and ans\n";
    std::cout << "            help        Show this help message\n";
    std::cout << "            exit / quit Exit the calculator\n\n";
}

void printHistory(const HistoryManager& history) {
    const std::vector<std::string>& entries = history.getEntries();
    if (entries.empty()) {
        std::cout << "History is empty.\n";
        return;
    }
    for (std::size_t i = 0; i < entries.size(); ++i) {
        std::cout << "  " << (i + 1) << ". " << entries[i] << "\n";
    }
}

void printVariables(const Evaluator& evaluator) {
    const std::unordered_map<std::string, double>& vars = evaluator.getVariables();
    if (!evaluator.hasAns() && vars.empty()) {
        std::cout << "No variables set.\n";
        return;
    }

    if (evaluator.hasAns()) {
        std::cout << "  ans = " << HistoryManager::formatNumber(evaluator.getAns()) << "\n";
    }

    std::vector<std::pair<std::string, double>> sortedVars(vars.begin(), vars.end());
    std::sort(sortedVars.begin(), sortedVars.end());
    for (std::size_t i = 0; i < sortedVars.size(); ++i) {
        std::cout << "  " << sortedVars[i].first << " = "
                  << HistoryManager::formatNumber(sortedVars[i].second) << "\n";
    }
}

} // namespace

int main() {
    Evaluator evaluator;
    HistoryManager history("history.txt");
    std::string rawInput;

    std::cout << "=== C++ Scientific Expression Evaluator ===\n";
    std::cout << "Type an expression, 'help', or 'exit' to quit.\n\n";

    while (true) {
        std::cout << "calc> ";
        if (!std::getline(std::cin, rawInput)) {
            break;
        }

        std::string input = trim(rawInput);
        if (input.empty()) {
            continue;
        }

        if (input == "exit" || input == "quit") {
            std::cout << "Goodbye!\n";
            break;
        }

        if (input == "help") {
            printHelp();
            continue;
        }

        if (input == "history") {
            printHistory(history);
            continue;
        }

        if (input == "vars") {
            printVariables(evaluator);
            continue;
        }

        if (input == "clear") {
            history.clear();
            std::cout << "History cleared.\n";
            continue;
        }

        if (input == "clear vars") {
            evaluator.clearVariables();
            std::cout << "Variables and 'ans' cleared.\n";
            continue;
        }

        try {
            double result = evaluator.evaluate(input);
            std::cout << "= " << HistoryManager::formatNumber(result) << "\n";
            history.addEntry(input, result);
        } catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    }

    return 0;
}
