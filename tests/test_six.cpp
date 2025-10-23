#include "../include/six.h"
#include <cassert>
#include <iostream>

void test_constructors() {
    std::cout << "Testing constructors..." << std::endl;
    
    Six default_num;
    assert(default_num.toString() == "0");
    
    Six size_num(3, 2);
    assert(size_num.toString() == "222");
    
    Six init_list_num({1, 2, 3});
    assert(init_list_num.toString() == "123");
    
    Six string_num("12345");
    assert(string_num.toString() == "12345");
    
    std::cout << "Constructor tests passed!" << std::endl;
}

void test_arithmetic() {
    std::cout << "Testing arithmetic..." << std::endl;
    
    Six a("12");
    Six b("23");
    Six sum = a.add(b);
    assert(sum.toString() == "35");
    
    Six c("35");
    Six d("12");
    Six diff = c.subtract(d);
    assert(diff.toString() == "23");
    
    std::cout << "Arithmetic tests passed!" << std::endl;
}

void test_comparison() {
    std::cout << "Testing comparison..." << std::endl;
    
    Six a("123");
    Six b("123");
    Six c("124");
    
    assert(a.equals(b));
    assert(!a.equals(c));
    assert(c.greater(a));
    assert(a.less(c));
    
    std::cout << "Comparison tests passed!" << std::endl;
}

void test_edge_cases() {
    std::cout << "Testing edge cases..." << std::endl;
    
    // Test with carry
    Six a("5");
    Six b("3");
    Six c = a.add(b);
    assert(c.toString() == "12"); // 5 + 3 = 8, в шестиричной 12
    
    // Test leading zeros removal
    Six d("000123");
    assert(d.toString() == "123");
    
    std::cout << "Edge cases tests passed!" << std::endl;
}

int main() {
    try {
        test_constructors();
        test_arithmetic();
        test_comparison();
        test_edge_cases();
        
        std::cout << "\n=== All tests passed! ===" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Test failed: " << e.what() << std::endl;
        return 1;
    }
}
