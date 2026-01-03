#ifndef STACK_ITERATOR_H
#define STACK_ITERATOR_H

#include <list>
#include "Iterator.h"
#include "StackError.h"

template <typename T>
class StackForwardIterator : public Iterator<T> {
private:
    typename std::list<T>::reverse_iterator current;
    typename std::list<T>::reverse_iterator end;

public:
    StackForwardIterator(std::list<T>& data)
        : current(data.rbegin()), end(data.rend()) {}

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
