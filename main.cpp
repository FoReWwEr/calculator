#include <iostream>
#include <limits>
#include <optional>
#include <string>

double getNumber(int order) {
    std::string input;
    double num{};

    std::cout << (order == 1 ? "Enter the first value: " : "Enter the second value: ");

    while (true) {
        std::getline(std::cin, input);
        size_t pos = 0;

        try {
            num = std::stod(input, &pos);
        } catch (...) {
            pos = 0;
        }

        if (pos != input.length()) {
            std::cout << "Invalid input. Try again: ";
            continue;
        }

        return num;
    }
}

char getOperation() {
    std::string input{};
    std::cout << "Enter the operator (+, -, *, / ) : ";

    while (true) {
        std::getline(std::cin, input);

        if (input.size() == 1) {
            char sign = input[0];

            if (sign == '+' || sign == '-' || sign == '*' || sign == '/')
                return sign;
        }

        std::cout << "Invalid operator. Try again: ";
    }
}

std::optional<double> calculate(double firstValue, char sign, double secondValue) {
    switch (sign) {
      case '+': return firstValue + secondValue;
      case '-': return firstValue - secondValue;
      case '*': return firstValue * secondValue;
      case '/': 
          if (secondValue == 0) {
              std::cout << "Error: Division by zero!\n";
              return std::nullopt;
          }
          return firstValue / secondValue;
      default:
          std::cout << "Unknown operator!\n";
          return std::nullopt;
    }
}

void printResult(std::optional<double> result) {
    if (result.has_value()) {
        std::cout << "Result: " << *result << '\n';
        std::cout << "\n-----------------------------\n\n";
    }
}

bool askExit() {
    while (true) {
        std::cout << "Do you want to continue? (y/n): ";
        char cont{};
        std::cin >> cont;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "\n-----------------------------\n\n";

        switch (cont) {
        case 'y':
        case 'Y':
            return true;
        case 'n':
        case 'N':
            return false;
        default:
            std::cout << "Invalid input. Please enter 'y' or 'n'.\n";
        }
    }
}

int main()
{
    while (true) {
        double firstValue{ getNumber(1) };
        char sign{ getOperation() };
        double secondValue{ getNumber(2) };

        printResult(calculate(firstValue, sign, secondValue));

        if (!askExit()) break;
    }

    return 0;
}
