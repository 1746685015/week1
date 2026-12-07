#ifndef KVECTOR_H
#define KVECTOR_H

#include <cstddef>

class KVector {
public:
    typedef int* Iterator;
    typedef const int* ConstIterator;

    KVector();
    KVector(const KVector& other);
    KVector& operator=(const KVector& other);
    ~KVector();

    void push_back(int value);
    void pop_back();
    std::size_t size() const;
    bool empty() const;
    int& at(int index);
    const int& at(int index) const;
    Iterator begin();
    Iterator end();
    ConstIterator begin() const;
    ConstIterator end() const;

private:
    int* data_;
    std::size_t size_;
    std::size_t capacity_;
};

#endif
