#pragma once

/// Element type stored in the CircularBuffer.
typedef char value_type;

/**
 * @brief Fixed-capacity circular (ring) buffer container.
 *
 * Elements are stored in a contiguous internal array accessed in a circular
 * manner. When the buffer is full, pushing new elements overwrites the oldest
 * elements at the opposite end.
 */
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

    /**
     * @brief Forward iterator providing mutable access to buffer elements.
     */
    class Iterator {
        friend class CircularBuffer;
        friend class ConstIterator;
        CircularBuffer* buffer_ = nullptr;
        int index_ = 0;
        Iterator(CircularBuffer* buffer, int index) : buffer_(buffer), index_(index) {}
    public:
        /// Constructs a default (singular) iterator not associated with any buffer.
        Iterator() = default;

        /**
         * @brief Dereferences the iterator.
         * @return Reference to the current element.
         * @throws std::out_of_range If the iterator is out of valid bounds (e.g., end()).
         */
        value_type& operator*() const;

        /**
         * @brief Pre-increment operator; advances the iterator to the next element.
         * @return Reference to this iterator after incrementing.
         */
        Iterator& operator++();

        /**
         * @brief Post-increment operator; advances the iterator to the next element.
         * @return Copy of the iterator prior to incrementing.
         */
        Iterator operator++(int);

        /// Checks whether two iterators refer to the same position in the same buffer.
        friend bool operator==(const Iterator& a, const Iterator& b) {
            return a.buffer_ == b.buffer_ && a.index_ == b.index_;
        }

        /// Checks whether two iterators refer to different positions or different buffers.
        friend bool operator!=(const Iterator& a, const Iterator& b) { return !(a == b); }
    };

    /**
     * @brief Forward iterator providing read-only access to buffer elements.
     */
    class ConstIterator {
        friend class CircularBuffer;
        const CircularBuffer* buffer_ = nullptr;
        int index_ = 0;
        ConstIterator(const CircularBuffer* buffer, int index) : buffer_(buffer), index_(index) {}
    public:
        /// Constructs a default (singular) const iterator not associated with any buffer.
        ConstIterator() = default;

        /// Implicitly converts a mutable Iterator into a ConstIterator.
        ConstIterator(const Iterator& it) : buffer_(it.buffer_), index_(it.index_) {}

        /**
         * @brief Dereferences the const iterator.
         * @return Const reference to the current element.
         * @throws std::out_of_range If the iterator is out of valid bounds (e.g., cend()).
         */
        const value_type& operator*() const;

        /**
         * @brief Pre-increment operator; advances the iterator to the next element.
         * @return Reference to this iterator after incrementing.
         */
        ConstIterator& operator++();

        /**
         * @brief Post-increment operator; advances the iterator to the next element.
         * @return Copy of the iterator prior to incrementing.
         */
        ConstIterator operator++(int);

        /// Checks whether two const iterators refer to the same position in the same buffer.
        friend bool operator==(const ConstIterator& a, const ConstIterator& b) {
            return a.buffer_ == b.buffer_ && a.index_ == b.index_;
        }

        /// Checks whether two const iterators refer to different positions or different buffers.
        friend bool operator!=(const ConstIterator& a, const ConstIterator& b) { return !(a == b); }
    };

    /// Returns a mutable iterator to the first element of the buffer.
    Iterator begin();

    /// Returns a mutable iterator to the element following the last element of the buffer.
    Iterator end();

    /// Returns a const iterator to the first element of the buffer.
    ConstIterator begin() const;

    /// Returns a const iterator to the element following the last element of the buffer.
    ConstIterator end() const;

    /// Returns a const iterator to the first element of the buffer.
    ConstIterator cbegin() const;

    /// Returns a const iterator to the element following the last element of the buffer.
    ConstIterator cend() const;

    /// Constructs an empty buffer with zero capacity.
    CircularBuffer();

    /// Destroys the buffer and releases allocated memory.
    ~CircularBuffer();

    /**
     * @brief Copy constructor; creates a deep copy of another CircularBuffer.
     * @param cb The buffer to copy from.
     */
    CircularBuffer(const CircularBuffer& cb);

    /**
     * @brief Constructs an empty buffer with the specified capacity.
     * @param capacity Maximum number of elements the buffer can hold.
     * @throws std::invalid_argument If capacity is negative.
     */
    explicit CircularBuffer(int capacity);

    /**
     * @brief Constructs a full buffer of the specified capacity filled with elem.
     * @param capacity Number of elements and maximum capacity of the buffer.
     * @param elem Value used to initialize all elements.
     * @throws std::invalid_argument If capacity is negative.
     */
    CircularBuffer(int capacity, const value_type& elem);

    /**
     * @brief Accesses the element at logical index i without bounds checking.
     * @param i Logical index of the element.
     * @return Reference to the element at index i.
     */
    value_type& operator[](int i);

    /**
     * @brief Accesses the element at logical index i without bounds checking (const).
     * @param i Logical index of the element.
     * @return Const reference to the element at index i.
     */
    const value_type& operator[](int i) const;

    /**
     * @brief Accesses the element at logical index i with bounds checking.
     * @param i Logical index of the element.
     * @return Reference to the element at index i.
     * @throws std::out_of_range If i < 0 or i >= size().
     */
    value_type& at(int i);

    /**
     * @brief Accesses the element at logical index i with bounds checking (const).
     * @param i Logical index of the element.
     * @return Const reference to the element at index i.
     * @throws std::out_of_range If i < 0 or i >= size().
     */
    const value_type& at(int i) const;

    /**
     * @brief Accesses the first element in the buffer.
     * @return Reference to the front element.
     * @throws std::out_of_range If the buffer is empty.
     */
    value_type& front();

    /**
     * @brief Accesses the last element in the buffer.
     * @return Reference to the back element.
     * @throws std::out_of_range If the buffer is empty.
     */
    value_type& back();

    /**
     * @brief Accesses the first element in the buffer (const).
     * @return Const reference to the front element.
     * @throws std::out_of_range If the buffer is empty.
     */
    const value_type& front() const;

    /**
     * @brief Accesses the last element in the buffer (const).
     * @return Const reference to the back element.
     * @throws std::out_of_range If the buffer is empty.
     */
    const value_type& back() const;

    /**
     * @brief Rearranges internal storage so that elements form a contiguous sequence starting at index 0.
     * @return Pointer to the first element of the linearized array, or nullptr if the buffer is empty.
     */
    value_type* linearize();

    /**
     * @brief Checks whether the internal storage is currently linearized.
     * @return true if the buffer is empty or the first element is at physical index 0; false otherwise.
     */
    bool is_linearized() const;

    /**
     * @brief Rotates the elements so that the element at index new_begin becomes the new front.
     * @param new_begin Logical index of the element that will become the new first element.
     * @throws std::out_of_range If new_begin is out of valid bounds.
     */
    void rotate(int new_begin);

    /// Returns the number of elements currently stored in the buffer.
    int size() const;

    /// Checks whether the buffer contains no elements.
    bool empty() const;

    /// Checks whether the buffer has reached its maximum capacity (size() == capacity()).
    bool full() const;

    /// Returns the number of additional elements that can be inserted without overwriting (capacity() - size()).
    int reserve() const;

    /// Returns the maximum number of elements the buffer can hold.
    int capacity() const;

    /**
     * @brief Changes the capacity of the buffer.
     *
     * If new_capacity is smaller than the current size, trailing elements are discarded.
     *
     * @param new_capacity The new capacity of the buffer.
     * @throws std::invalid_argument If new_capacity is negative.
     */
    void set_capacity(int new_capacity);

    /**
     * @brief Resizes the buffer to contain new_size elements.
     *
     * If new_size exceeds capacity(), capacity is increased to new_size.
     * New elements are initialized with item; excess elements are discarded.
     *
     * @param new_size The new number of elements.
     * @param item Value used to fill newly added elements.
     * @throws std::invalid_argument If new_size is negative.
     */
    void resize(int new_size, const value_type& item = value_type());

    /**
     * @brief Copy assignment operator; replaces contents with a deep copy of cb.
     * @param cb The buffer to assign from.
     * @return Reference to this buffer.
     */
    CircularBuffer& operator=(const CircularBuffer& cb);

    /**
     * @brief Exchanges the contents and capacity of this buffer with cb in constant time.
     * @param cb The buffer to swap with.
     */
    void swap(CircularBuffer& cb);

    /**
     * @brief Appends an element to the back of the buffer.
     *
     * If the buffer is full, the oldest (front) element is overwritten.
     * Does nothing if capacity() == 0.
     *
     * @param item Element to append.
     */
    void push_back(const value_type& item = value_type());

    /**
     * @brief Prepends an element to the front of the buffer.
     *
     * If the buffer is full, the newest (back) element is overwritten.
     * Does nothing if capacity() == 0.
     *
     * @param item Element to prepend.
     */
    void push_front(const value_type& item = value_type());

    /**
     * @brief Removes the last element from the buffer.
     * @throws std::out_of_range If the buffer is empty.
     */
    void pop_back();

    /**
     * @brief Removes the first element from the buffer.
     * @throws std::out_of_range If the buffer is empty.
     */
    void pop_front();

    /**
     * @brief Inserts an element at logical index pos, shifting subsequent elements right.
     *
     * If the buffer is full and pos < size(), the last element is discarded.
     * If the buffer is full and pos == size(), behaves like push_back(item).
     *
     * @param pos Logical insertion index in the range [0, size()].
     * @param item Element to insert.
     * @throws std::out_of_range If pos < 0 or pos > size().
     */
    void insert(int pos, const value_type& item = value_type());

    /**
     * @brief Removes elements in the half-open range [first, last).
     * @param first Start index of the range (inclusive).
     * @param last End index of the range (exclusive).
     * @throws std::out_of_range If first < 0, last < first, or last > size().
     */
    void erase(int first, int last);

    /// Removes all elements from the buffer without changing its capacity.
    void clear();
};

/**
 * @brief Compares two CircularBuffer instances for element-wise equality.
 * @return true if both buffers have the same size and equal elements in the same order.
 */
bool operator==(const CircularBuffer& a, const CircularBuffer& b);

/**
 * @brief Compares two CircularBuffer instances for inequality.
 * @return true if the buffers differ in size or any corresponding element.
 */
bool operator!=(const CircularBuffer& a, const CircularBuffer& b);