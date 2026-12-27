#include "CircularBuffer.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

int CircularBuffer::phys_index(int i) const {
    return (head_ + i) % capacity_;
}

void CircularBuffer::check_index(int i) const {
    if (i < 0 || i >= size_) {
        throw std::out_of_range("CircularBuffer: index out of range");
    }
}

void CircularBuffer::check_not_empty() const {
    if (empty()) {
        throw std::out_of_range("CircularBuffer: buffer is empty");
    }
}

CircularBuffer::CircularBuffer()
    : buffer_(nullptr), head_(0), size_(0), capacity_(0) {}

CircularBuffer::~CircularBuffer() {
    delete[] buffer_;
}

CircularBuffer::CircularBuffer(const CircularBuffer& cb)
    : buffer_(nullptr), head_(0), size_(cb.size_), capacity_(cb.capacity_) {
    if (capacity_ > 0) {
        buffer_ = new value_type[capacity_];
        for (int i = 0; i < size_; ++i) {
            buffer_[i] = cb[i];
        }
    }
}

CircularBuffer::CircularBuffer(int capacity)
    : buffer_(nullptr), head_(0), size_(0), capacity_(capacity) {
    if (capacity < 0) {
        throw std::invalid_argument("CircularBuffer: negative capacity");
    }
    if (capacity_ > 0) {
        buffer_ = new value_type[capacity_];
    }
}

CircularBuffer::CircularBuffer(int capacity, const value_type& elem)
    : buffer_(nullptr), head_(0), size_(capacity), capacity_(capacity) {
    if (capacity < 0) {
        throw std::invalid_argument("CircularBuffer: negative capacity");
    }
    if (capacity_ > 0) {
        buffer_ = new value_type[capacity_];
        std::fill(buffer_, buffer_ + capacity_, elem);
    }
}

value_type& CircularBuffer::operator[](int i) {
    return buffer_[phys_index(i)];
}

const value_type& CircularBuffer::operator[](int i) const {
    return buffer_[phys_index(i)];
}

value_type& CircularBuffer::at(int i) {
    check_index(i);
    return (*this)[i];
}

const value_type& CircularBuffer::at(int i) const {
    check_index(i);
    return (*this)[i];
}

value_type& CircularBuffer::front() {
    check_not_empty();
    return buffer_[head_];
}

value_type& CircularBuffer::back() {
    check_not_empty();
    return buffer_[phys_index(size_ - 1)];
}

const value_type& CircularBuffer::front() const {
    check_not_empty();
    return buffer_[head_];
}

const value_type& CircularBuffer::back() const {
    check_not_empty();
    return buffer_[phys_index(size_ - 1)];
}

value_type* CircularBuffer::linearize() {
    if (empty()) {
        head_ = 0;
        return nullptr;
    }
    if (head_ == 0) {
        return buffer_;
    }
    value_type* tmp = new value_type[size_];
    for (int i = 0; i < size_; ++i) {
        tmp[i] = (*this)[i];
    }
    std::copy(tmp, tmp + size_, buffer_);
    delete[] tmp;
    head_ = 0;
    return buffer_;
}

bool CircularBuffer::is_linearized() const {
    return empty() || head_ == 0;
}

void CircularBuffer::rotate(int new_begin) {
    if (empty()) {
        if (new_begin != 0) {
            throw std::out_of_range("CircularBuffer: rotate index out of range");
        }
        return;
    }
    check_index(new_begin);
    if (new_begin == 0) {
        return;
    }
    if (full()) {
        head_ = phys_index(new_begin);
        return;
    }
    for (int i = 0; i < new_begin; ++i) {
        value_type val = front();
        pop_front();
        push_back(val);
    }
}

int CircularBuffer::size() const {
    return size_;
}

bool CircularBuffer::empty() const {
    return size_ == 0;
}

bool CircularBuffer::full() const {
    return size_ == capacity_;
}

int CircularBuffer::reserve() const {
    return capacity_ - size_;
}

int CircularBuffer::capacity() const {
    return capacity_;
}

void CircularBuffer::set_capacity(int new_capacity) {
    if (new_capacity < 0) {
        throw std::invalid_argument("CircularBuffer: negative capacity");
    }
    if (new_capacity == capacity_) {
        return;
    }
    if (new_capacity == 0) {
        delete[] buffer_;
        buffer_ = nullptr;
        head_ = 0;
        size_ = 0;
        capacity_ = 0;
        return;
    }
    value_type* new_buf = new value_type[new_capacity];
    int new_size = std::min(size_, new_capacity);
    for (int i = 0; i < new_size; ++i) {
        new_buf[i] = (*this)[i];
    }
    delete[] buffer_;
    buffer_ = new_buf;
    head_ = 0;
    size_ = new_size;
    capacity_ = new_capacity;
}

void CircularBuffer::resize(int new_size, const value_type& item) {
    if (new_size < 0) {
        throw std::invalid_argument("CircularBuffer: negative size");
    }
    if (new_size > capacity_) {
        set_capacity(new_size);
    }
    if (new_size > size_) {
        while (size_ < new_size) {
            push_back(item);
        }
        return;
    }
    size_ = new_size;
    if (size_ == 0) {
        head_ = 0;
    }
}

CircularBuffer& CircularBuffer::operator=(const CircularBuffer& cb) {
    CircularBuffer tmp(cb);
    swap(tmp);
    return *this;
}

void CircularBuffer::swap(CircularBuffer& cb) {
    std::swap(buffer_, cb.buffer_);
    std::swap(head_, cb.head_);
    std::swap(size_, cb.size_);
    std::swap(capacity_, cb.capacity_);
}

void CircularBuffer::push_back(const value_type& item) {
    if (capacity_ == 0) {
        return;
    }
    if (size_ < capacity_) {
        buffer_[phys_index(size_)] = item;
        ++size_;
    } else {
        buffer_[head_] = item;
        head_ = (head_ + 1) % capacity_;
    }
}

void CircularBuffer::push_front(const value_type& item) {
    if (capacity_ == 0) {
        return;
    }
    head_ = (head_ - 1 + capacity_) % capacity_;
    buffer_[head_] = item;
    if (size_ < capacity_) {
        ++size_;
    }
}

void CircularBuffer::pop_back() {
    check_not_empty();
    --size_;
    if (size_ == 0) {
        head_ = 0;
    }
}

void CircularBuffer::pop_front() {
    check_not_empty();
    head_ = (head_ + 1) % capacity_;
    --size_;
    if (size_ == 0) {
        head_ = 0;
    }
}

void CircularBuffer::insert(int pos, const value_type& item) {
    if (pos < 0 || pos > size_) {
        throw std::out_of_range("CircularBuffer: insert position out of range");
    }
    if (capacity_ == 0) {
        return;
    }
    if (size_ < capacity_) {
        for (int i = size_; i > pos; --i) {
            buffer_[phys_index(i)] = buffer_[phys_index(i - 1)];
        }
        buffer_[phys_index(pos)] = item;
        ++size_;
        return;
    }
    if (pos == size_) {
        push_back(item);
        return;
    }
    for (int i = size_ - 1; i > pos; --i) {
        buffer_[phys_index(i)] = buffer_[phys_index(i - 1)];
    }
    buffer_[phys_index(pos)] = item;
}

void CircularBuffer::erase(int first, int last) {
    if (first < 0 || last < first || last > size_) {
        throw std::out_of_range("CircularBuffer: invalid erase range");
    }
    int count = last - first;
    if (count == 0) {
        return;
    }
    for (int i = last; i < size_; ++i) {
        buffer_[phys_index(i - count)] = buffer_[phys_index(i)];
    }
    size_ -= count;
    if (size_ == 0) {
        head_ = 0;
    }
}

void CircularBuffer::clear() {
    head_ = 0;
    size_ = 0;
}

bool operator==(const CircularBuffer& a, const CircularBuffer& b) {
    if (a.size() != b.size()) {
        return false;
    }
    for (int i = 0; i < a.size(); ++i) {
        if (a[i] != b[i]) {
            return false;
        }
    }
    return true;
}

bool operator!=(const CircularBuffer& a, const CircularBuffer& b) {
    return !(a == b);
}

CircularBuffer::Iterator CircularBuffer::begin() {
    return Iterator(this, 0);
}

CircularBuffer::Iterator CircularBuffer::end() {
    return Iterator(this, size_);
}

CircularBuffer::ConstIterator CircularBuffer::cbegin() const {
    return ConstIterator(this, 0);
}

CircularBuffer::ConstIterator CircularBuffer::cend() const {
    return ConstIterator(this, size_);
}

CircularBuffer::ConstIterator CircularBuffer::begin() const {
    return cbegin();
}

CircularBuffer::ConstIterator CircularBuffer::end() const {
    return cend();
}

value_type& CircularBuffer::Iterator::operator*() const {
    return buffer_->at(index_);
}

CircularBuffer::Iterator& CircularBuffer::Iterator::operator++() {
    ++index_;
    return *this;
}

CircularBuffer::Iterator CircularBuffer::Iterator::operator++(int) {
    Iterator previous = *this;
    ++*this;
    return previous;
}

const value_type& CircularBuffer::ConstIterator::operator*() const {
    return buffer_->at(index_);
}

CircularBuffer::ConstIterator& CircularBuffer::ConstIterator::operator++() {
    ++index_;
    return *this;
}

CircularBuffer::ConstIterator CircularBuffer::ConstIterator::operator++(int) {
    ConstIterator previous = *this;
    ++*this;
    return previous;
}