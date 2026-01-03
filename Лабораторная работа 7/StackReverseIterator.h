#ifndef STACK_REVERSE_ITERATOR_H
#define STACK_REVERSE_ITERATOR_H

#include <list>
#include "Iterator.h"
#include "StackError.h"

template <typename T>
class StackReverseIterator : public Iterator<T> {
private:
    typename std::list<T>::iterator current;
    typename std::list<T>::iterator end;

public:
    StackReverseIterator(std::list<T>& data)
        : current(data.begin()), end(data.end()) {}

    bool hasNext() const override {
        return current != end;
    }

    T& next() override {
        if (!hasNext()) {
            throw StackIteratorErr();
        }
        return *current++;
    }
};

#endif
