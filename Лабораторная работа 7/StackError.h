#ifndef STACK_ERROR_H
#define STACK_ERROR_H

#include <iostream>

class StackError {
public:
    virtual void ErrMsg() const {
        std::cout << "Stack error\n";
#ifndef DEBUG
        throw *this;
#endif
    }

    virtual ~StackError() {}
};

class StackEmptyErr : public StackError {
public:
    void ErrMsg() const override {
        std::cout << "Error: stack is empty\n";
#ifndef DEBUG
        throw *this;
#endif
    }
};

class StackIteratorErr : public StackError {
public:
    void ErrMsg() const override {
        std::cout << "Error: iterator out of range\n";
#ifndef DEBUG
        throw *this;
#endif
    }
};

#endif

