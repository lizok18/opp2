#include "include/six.h"
#include <iostream>

int main() {
    try {
        std::cout << "=== Testing Six Class ===" << std::endl;
        
        // Тестирование конструкторов
        Six num1("12345");
        Six num2("54321");
        Six num3({1, 2, 3, 4, 5});
        Six num4(3, 2); // "222"
        Six num5; // "0"

        std::cout << "num1: " << num1.toString() << std::endl;
        std::cout << "num2: " << num2.toString() << std::endl;
        std::cout << "num3: " << num3.toString() << std::endl;
        std::cout << "num4: " << num4.toString() << std::endl;
        std::cout << "num5: " << num5.toString() << std::endl;

        // Арифметические операции
        std::cout << "\n=== Arithmetic Operations ===" << std::endl;
        Six sum = num1.add(num2);
        Six diff = num2.subtract(num1);

        std::cout << num1.toString() << " + " << num2.toString() << " = " << sum.toString() << std::endl;
        std::cout << num2.toString() << " - " << num1.toString() << " = " << diff.toString() << std::endl;

        // Операции сравнения
        std::cout << "\n=== Comparison Operations ===" << std::endl;
        std::cout << num1.toString() << " equals " << num3.toString() << ": " << (num1.equals(num3) ? "true" : "false") << std::endl;
        std::cout << num1.toString() << " greater than " << num4.toString() << ": " << (num1.greater(num4) ? "true" : "false") << std::endl;
        std::cout << num4.toString() << " less than " << num1.toString() << ": " << (num4.less(num1) ? "true" : "false") << std::endl;

        // Копирование
        std::cout << "\n=== Copy Operation ===" << std::endl;
        Six copy = num1.copy();
        std::cout << "Copy of " << num1.toString() << " is " << copy.toString() << std::endl;

        // Тест сложения с переносом
        std::cout << "\n=== Test with Carry ===" << std::endl;
        Six a("5");  // 5 в шестиричной
        Six b("3");  // 3 в шестиричной
        Six c = a.add(b); // 5 + 3 = 8, в шестиричной 12
        std::cout << a.toString() << " + " << b.toString() << " = " << c.toString() << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
