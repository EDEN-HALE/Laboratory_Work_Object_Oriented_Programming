
#ifndef STACK_H
#define STACK_H

#include <list>
#include <initializer_list>
#include <cstddef>
#include <string>
#include <iostream>

#include "StackError.h"
#include "SmartPtr.h"  

template <typename T>
class Stack {
private:
    std::list<T> data;
    std::string markName;  

public:
    Stack(const std::string& name = "") : markName(name) {
#ifdef DEBUG
        std::cout << "Stack default constructor for " << markName << std::endl;
#endif
    }

    Stack(std::initializer_list<T> il, const std::string& name = "") : data(il), markName(name) {
#ifdef DEBUG
        std::cout << "Stack initializer list constructor for " << markName << std::endl;
#endif
    }

    Stack(const Stack& other) : data(other.data), markName(other.markName + "_copy") {
#ifdef DEBUG
        std::cout << "Stack copy constructor for " << markName << std::endl;
#endif
    }

    Stack& operator=(const Stack& other) {
        if (this != &other) {
            data = other.data;
            markName = other.markName + "_assigned";
#ifdef DEBUG
            std::cout << "Stack copy assignment for " << markName << std::endl;
#endif
        }
        return *this;
    }

    Stack(Stack&& other) noexcept : data(std::move(other.data)), markName(std::move(other.markName) + "_moved") {
#ifdef DEBUG
        std::cout << "Stack move constructor for " << markName << std::endl;
#endif
    }

    Stack& operator=(Stack&& other) noexcept {
        if (this != &other) {
            data = std::move(other.data);
            markName = std::move(other.markName) + "_move_assigned";
#ifdef DEBUG
            std::cout << "Stack move assignment for " << markName << std::endl;
#endif
        }
        return *this;
    }

    ~Stack() {
#ifdef DEBUG
        std::cout << "Stack destructor for " << markName << std::endl;
#endif
    }

    void push(const T& val) {
        data.push_back(val);
    }

    void pop() {
        if (data.empty()) {
            throw StackPopErr();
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
};

#endif 