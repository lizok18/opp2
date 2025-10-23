#ifndef SIX_H
#define SIX_H

#include <string>
#include <initializer_list>

class Six {
private:
    unsigned char* _data;
    size_t _size;

public:
    // Конструкторы как в образце Array
    Six();
    Six(const size_t &n, unsigned char t = 0);
    Six(const std::initializer_list<unsigned char> &t);
    Six(const std::string &t);
    Six(const Six &other);
    Six(Six&& other) noexcept;
    virtual ~Six() noexcept;

    // Арифметические операции
    Six add(const Six& other) const;
    Six subtract(const Six& other) const;
    Six copy() const;

    // Операции сравнения
    bool equals(const Six& other) const;
    bool greater(const Six& other) const;
    bool less(const Six& other) const;

    // Утилиты
    size_t size() const;
    std::string toString() const;
};

#endif
