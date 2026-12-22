#include <iostream>
#include <string>

int main() {
    std::string input;

    std::cout << "=== C++ Scientific Expression Evaluator ===\n";
    std::cout << "Type an expression, 'help', or 'exit' to quit.\n\n";

    while (true) {
        std::cout << "calc> ";
        if (!std::getline(std::cin, input)) {
            break;
        }

        if (input.empty()) continue;

        if (input == "exit" || input == "quit") {
            std::cout << "Goodbye!\n";
            break;
        }

        if (input == "help") {
            std::cout << "Commands: help, exit\n";
            std::cout << "Example:  3 + 4 * (2 - 1)\n";
            continue;
        }

        // Day 2-4: Tokenizer -> Parser -> Evaluator will plug in right here
        std::cout << "You entered: " << input << "\n";
    }

    return 0;
}