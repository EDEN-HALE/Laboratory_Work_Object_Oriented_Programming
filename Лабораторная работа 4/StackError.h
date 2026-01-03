
#ifndef STACK_ERROR_H
#define STACK_ERROR_H

#include <iostream>
#include <string>


class StackError {
public:
    virtual void ErrMsg() const {
        std::cout << "Stack error" << std::endl;
        Continue();
    }

    void Continue() const {
#ifdef DEBUG
        std::cout << "Debug: program is being continued" << std::endl;
#else
        throw *this;
#endif
    }

    virtual ~StackError() {}
};

class StackPopErr : public StackError {
public:
    void ErrMsg() const override {
        std::cout << "Stack pop error: cannot pop from empty stack" << std::endl;
        Continue();
    }
};

class StackEmptyErr : public StackError {
public:
    void ErrMsg() const override {
        std::cout << "Stack access error: cannot access top of empty stack" << std::endl;
        Continue();
    }
};

#endif 