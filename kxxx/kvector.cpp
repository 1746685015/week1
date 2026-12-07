#include "kvector.h"
#include <limits>
#include <stdexcept>

KVector::KVector() : data_(nullptr), size_(0), capacity_(0) {}

KVector::KVector(const KVector& other)
    : data_(other.capacity_ ? new int[other.capacity_] : nullptr),
      size_(other.size_), capacity_(other.capacity_) {
    for (std::size_t i = 0; i < size_; ++i) data_[i] = other.data_[i];
}

KVector& KVector::operator=(const KVector& other) {
    if (this != &other) {
        KVector copy(other);
        int* oldData = data_;
        data_ = copy.data_;
        copy.data_ = oldData;
        std::size_t oldSize = size_;
        size_ = copy.size_;
        copy.size_ = oldSize;
        std::size_t oldCapacity = capacity_;
        capacity_ = copy.capacity_;
        copy.capacity_ = oldCapacity;
    }
    return *this;
}

KVector::~KVector() { delete[] data_; }

void KVector::push_back(int value) {
    if (size_ == capacity_) {
        // Start at one and double thereafter; reallocation invalidates all iterators.
        const std::size_t maxCapacity = std::numeric_limits<std::size_t>::max() / sizeof(int);
        if (capacity_ > maxCapacity / 2) throw std::length_error("KVector capacity overflow");
        const std::size_t newCapacity = capacity_ ? capacity_ * 2 : 1;
        int* newData = new int[newCapacity];
        for (std::size_t i = 0; i < size_; ++i) newData[i] = data_[i];
        delete[] data_;
        data_ = newData;
        capacity_ = newCapacity;
    }
    data_[size_++] = value;
}

void KVector::pop_back() {
    if (empty()) throw std::out_of_range("pop_back on empty KVector");
    --size_; // The removed element and the old end iterator are invalidated.
}
std::size_t KVector::size() const { return size_; }
bool KVector::empty() const { return size_ == 0; }
int& KVector::at(int index) {
    if (index < 0 || static_cast<std::size_t>(index) >= size_) throw std::out_of_range("KVector index out of range");
    return data_[index];
}
const int& KVector::at(int index) const {
    if (index < 0 || static_cast<std::size_t>(index) >= size_) throw std::out_of_range("KVector index out of range");
    return data_[index];
}
KVector::Iterator KVector::begin() { return data_; }
KVector::Iterator KVector::end() { return data_ ? data_ + size_ : data_; }
KVector::ConstIterator KVector::begin() const { return data_; }
KVector::ConstIterator KVector::end() const { return data_ ? data_ + size_ : data_; }
