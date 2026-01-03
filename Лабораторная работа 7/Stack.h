#ifndef STACK_H
#define STACK_H

#include <list>
#include <string>
#include <initializer_list>
#include <utility>

#include "StackError.h"
#include "Iterator.h"
#include "StackIterator.h"
#include "StackReverseIterator.h"

template <typename T>
class Stack {
private:
    std::list<T> data;
    std::string name;

public:
    Stack(const std::string& n = "") : name(n) {}

    Stack(std::initializer_list<T> il, const std::string& n = "")
        : data(il), name(n) {}

    Stack(const Stack& other)
        : data(other.data), name(other.name + "_copy") {}

    Stack& operator=(const Stack& other) {
        if (this != &other) {
            data = other.data;
            name = other.name + "_assigned";
        }
        return *this;
    }

    Stack(Stack&& other) noexcept
        : data(std::move(other.data)),
          name(std::move(other.name) + "_moved") {}

    Stack& operator=(Stack&& other) noexcept {
        if (this != &other) {
            data = std::move(other.data);
            name = std::move(other.name) + "_move_assigned";
        }
        return *this;
    }

    void push(const T& value) {
        data.push_back(value);
    }

    void pop() {
        if (data.empty()) {
            throw StackEmptyErr();
        }
        data.pop_back();
    }

    T& top() {
        if (data.empty()) {
            throw StackEmptyErr();
        }
        return data.back();
    }

    const T& top() const {
        if (data.empty()) {
            throw StackEmptyErr();
        }
        return data.back();
    }

    bool empty() const {
        return data.empty();
    }

    size_t size() const {
        return data.size();
    }

    void clear() {
        data.clear();
    }

    // ===== Iterator factory methods =====

    Iterator<T>* createForwardIterator() {
        if (data.empty()) {
            throw StackEmptyErr();
        }
        return new StackForwardIterator<T>(data);
    }

    Iterator<T>* createReverseIterator() {
        if (data.empty()) {
            throw StackEmptyErr();
        }
        return new StackReverseIterator<T>(data);
    }
};

#endif
