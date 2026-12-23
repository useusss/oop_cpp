#pragma once

typedef char value_type;

class CircularBuffer {
private:
    value_type* buffer_;
    int head_;
    int size_;
    int capacity_;

    int phys_index(int i) const;
    void check_index(int i) const;
    void check_not_empty() const;

public:
    class ConstIterator;

    class Iterator {
        friend class CircularBuffer;
        friend class ConstIterator;
        CircularBuffer* buffer_ = nullptr;
        int index_ = 0;
        Iterator(CircularBuffer* buffer, int index) : buffer_(buffer), index_(index) {}
    public:
        Iterator() = default;
        value_type& operator*() const;
        Iterator& operator++();
        Iterator operator++(int);
        friend bool operator==(const Iterator& a, const Iterator& b) {
            return a.buffer_ == b.buffer_ && a.index_ == b.index_;
        }
        friend bool operator!=(const Iterator& a, const Iterator& b) { return !(a == b); }
    };

    class ConstIterator {
        friend class CircularBuffer;
        const CircularBuffer* buffer_ = nullptr;
        int index_ = 0;
        ConstIterator(const CircularBuffer* buffer, int index) : buffer_(buffer), index_(index) {}
    public:
        ConstIterator() = default;
        ConstIterator(const Iterator& it) : buffer_(it.buffer_), index_(it.index_) {}
        const value_type& operator*() const;
        ConstIterator& operator++();
        ConstIterator operator++(int);
        friend bool operator==(const ConstIterator& a, const ConstIterator& b) {
            return a.buffer_ == b.buffer_ && a.index_ == b.index_;
        }
        friend bool operator!=(const ConstIterator& a, const ConstIterator& b) { return !(a == b); }
    };

    Iterator begin();
    Iterator end();
    ConstIterator begin() const;
    ConstIterator end() const;
    ConstIterator cbegin() const;
    ConstIterator cend() const;

    CircularBuffer();

    ~CircularBuffer();

    CircularBuffer(const CircularBuffer& cb);

    explicit CircularBuffer(int capacity);
    CircularBuffer(int capacity, const value_type& elem);

    value_type& operator[](int i);
    const value_type& operator[](int i) const;
    value_type& at(int i);
    const value_type& at(int i) const;
    value_type& front();
    value_type& back();
    const value_type& front() const;
    const value_type& back() const;
    value_type* linearize();
    bool is_linearized() const;

    void rotate(int new_begin);
    int size() const;
    bool empty() const;
    bool full() const;
    int reserve() const;
    int capacity() const;

    void set_capacity(int new_capacity);

    void resize(int new_size, const value_type& item = value_type());

    CircularBuffer& operator=(const CircularBuffer& cb);
    void swap(CircularBuffer& cb);
    void push_back(const value_type& item = value_type());

    void push_front(const value_type& item = value_type());

    void pop_back();
    void pop_front();

    void insert(int pos, const value_type& item = value_type());

    void erase(int first, int last);

    void clear();
};

bool operator==(const CircularBuffer& a, const CircularBuffer& b);
bool operator!=(const CircularBuffer& a, const CircularBuffer& b);