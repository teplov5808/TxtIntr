#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <cstring>

void print_help() {
    std::cout << "Аддитивный калькулятор\n";
    std::cout << "Поддерживаемые операции:\n";
    std::cout << "  -o summa        - суммирование всех операндов\n";
    std::cout << "  -o subtract     - вычитание из первого операнда всех остальных\n";
    std::cout << "Количество операндов: от 4 до 6\n";
    std::cout << "Примеры использования:\n";
    std::cout << "  calculator -o summa 1 2 3 4 5\n";
    std::cout << "  calculator --operation subtract 10 2 3 1 4\n";
}

bool parse_arguments(int argc, char* argv[], std::string& operation, std::vector<double>& operands) {
    // Если аргументов недостаточно
    if (argc < 7) {
        return false;
    }

    bool operation_found = false;
    
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        
        if (arg == "-o" || arg == "--operation") {
            if (i + 1 < argc) {
                operation = argv[++i];
                operation_found = true;
            } else {
                std::cerr << "Ошибка: после флага операции должно быть указано название операции\n";
                return false;
            }
        } else {
            // Проверяем, не является ли аргумент флагом операции
            if (arg.find("-") == 0) {
                std::cerr << "Ошибка: неизвестный флаг '" << arg << "'\n";
                return false;
            }
            
            // Пробуем преобразовать в число
            try {
                double num = std::stod(arg);
                operands.push_back(num);
            } catch (const std::exception& e) {
                std::cerr << "Ошибка: '" << arg << "' не является числом\n";
                return false;
            }
        }
    }
    
    return operation_found;
}

double calculate_summa(const std::vector<double>& operands) {
    double result = 0;
    for (double num : operands) {
        result += num;
    }
    return result;
}

double calculate_subtract(const std::vector<double>& operands) {
    if (operands.empty()) return 0;
    
    double result = operands[0];
    for (size_t i = 1; i < operands.size(); ++i) {
        result -= operands[i];
    }
    return result;
}

int main(int argc, char* argv[]) {
    if (argc == 1) {
        print_help();
        return 0;
    }

    std::string operation;
    std::vector<double> operands;

    if (!parse_arguments(argc, argv, operation, operands)) {
        if (argc > 1 && (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0)) {
            print_help();
            return 0;
        }
        std::cerr << "Ошибка: неверное количество аргументов или формат команды\n";
        std::cerr << "Используйте -h или --help для справки\n";
        return 1;
    }

    // Проверка количества операндов
    if (operands.size() < 4 || operands.size() > 6) {
        std::cerr << "Ошибка: количество операндов должно быть от 4 до 6. Получено: " << operands.size() << "\n";
        print_help();
        return 1;
    }

    // Проверка и выполнение операции
    if (operation == "summa") {
        double result = calculate_summa(operands);
        std::cout << "Результат суммирования: " << result << "\n";
    } else if (operation == "subtract") {
        double result = calculate_subtract(operands);
        std::cout << "Результат вычитания: " << result << "\n";
    } else {
        std::cerr << "Ошибка: неизвестная операция '" << operation << "'\n";
        std::cerr << "Поддерживаемые операции: summa, subtract\n";
        return 1;
    }

    return 0;
}