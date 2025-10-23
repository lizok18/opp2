#include "../include/six.h"
#include <iostream>
#include <algorithm>
#include <stdexcept>


void removeLeadingZeros(unsigned char*& data, size_t& size) {
    while (size > 1 && data[size - 1] == 0) {
        size--;
    }
}


Six::Six() : _data(new unsigned char[1]), _size(1) {
    _data[0] = 0;
}

Six::Six(const size_t& n, unsigned char t) : _size(n) {
    if (n == 0) throw std::invalid_argument("Size cannot be zero");
    if (t >= 6) throw std::invalid_argument("Digit must be 0-5");

    _data = new unsigned char[_size];
    for (size_t i = 0; i < _size; ++i) {
        _data[i] = t;
    }
}

Six::Six(const std::initializer_list<unsigned char>& t) : _size(t.size()) {
    if (_size == 0) {
        _data = new unsigned char[1];
        _data[0] = 0;
        _size = 1;
        return;
    }

    _data = new unsigned char[_size];
    size_t i = 0;
    for (unsigned char digit : t) {
        if (digit >= 6) {
            delete[] _data;
            throw std::invalid_argument("Digit must be 0-5");
        }
        _data[_size - 1 - i++] = digit; 
    }
    removeLeadingZeros(_data, _size);
}

Six::Six(const std::string& t) : _size(t.length()) {
    if (_size == 0) {
        _data = new unsigned char[1];
        _data[0] = 0;
        _size = 1;
        return;
    }

    _data = new unsigned char[_size];
    for (size_t i = 0; i < _size; ++i) {
        char c = t[_size - 1 - i];
        if (c < '0' || c > '5') {
            delete[] _data;
            throw std::invalid_argument("Invalid digit");
        }
        _data[i] = c - '0';
    }
    removeLeadingZeros(_data, _size);
}

Six::Six(const Six& other) : _size(other._size) {
    _data = new unsigned char[_size];
    for (size_t i = 0; i < _size; ++i) {
        _data[i] = other._data[i];
    }
}

Six::Six(Six&& other) noexcept : _data(other._data), _size(other._size) {
    other._data = nullptr;
    other._size = 0;
}

Six::~Six() noexcept {
    delete[] _data;
}

Six Six::add(const Six& other) const {
    size_t maxSize = std::max(_size, other._size);
    Six result;
    delete[] result._data;

    result._size = maxSize + 1;
    result._data = new unsigned char[result._size](); 

    unsigned char carry = 0;
    for (size_t i = 0; i < maxSize || carry; ++i) {
        unsigned char sum = carry;
        if (i < _size) sum += _data[i];
        if (i < other._size) sum += other._data[i];

        carry = sum / 6;
        result._data[i] = sum % 6;
    }

    removeLeadingZeros(result._data, result._size);
    return result;
}

Six Six::subtract(const Six& other) const {
    if (less(other)) {
        throw std::invalid_argument("Cannot subtract larger number");
    }

    Six result;
    delete[] result._data;

    result._size = _size;
    result._data = new unsigned char[result._size];

    unsigned char borrow = 0;
    for (size_t i = 0; i < _size; ++i) {
        int current = _data[i] - borrow;
        int subtrahend = (i < other._size) ? other._data[i] : 0;

        if (current < subtrahend) {
            current += 6;
            borrow = 1;
        } else {
            borrow = 0;
        }

        result._data[i] = current - subtrahend;
    }

    removeLeadingZeros(result._data, result._size);
    return result;
}

Six Six::copy() const {
    return Six(*this);
}

bool Six::equals(const Six& other) const {
    if (_size != other._size) return false;

    for (size_t i = 0; i < _size; ++i) {
        if (_data[i] != other._data[i]) return false;
    }
    return true;
}

bool Six::greater(const Six& other) const {
    if (_size != other._size) {
        return _size > other._size;
    }

    for (int i = _size - 1; i >= 0; --i) {
        if (_data[i] != other._data[i]) {
            return _data[i] > other._data[i];
        }
    }
    return false;
}

bool Six::less(const Six& other) const {
    if (_size != other._size) {
        return _size < other._size;
    }

    for (int i = _size - 1; i >= 0; --i) {
        if (_data[i] != other._data[i]) {
            return _data[i] < other._data[i];
        }
    }
    return false;
}

// Утилиты
size_t Six::size() const {
    return _size;
}

std::string Six::toString() const {
    if (_size == 0) return "0";

    std::string result;
    for (int i = _size - 1; i >= 0; --i) {
        result += static_cast<char>('0' + _data[i]);
    }
    return result;
}
