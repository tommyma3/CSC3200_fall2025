#pragma once
#include <stdexcept>
#include <cstddef>
#include <iterator>

namespace student_std {


    template <typename T>
    class vector {
        public:
            using size_type = std::size_t;
            using difference_type = std::ptrdiff_t;
            using value_type = T;


            class iterator {
                public:
                    using difference_type = std::ptrdiff_t;
                    using value_type = T;
                    using pointer = T*;
                    using reference = T&;
                    using iterator_category = std::random_access_iterator_tag;

                    iterator();
                    iterator(T* p);
                    iterator(const iterator& other);
                    iterator& operator=(const iterator& other);
                    ~iterator();

                    iterator& operator++();
                    iterator& operator--();
                    iterator operator++(int);
                    iterator operator--(int);
                    bool operator<(const iterator& other) const;
                    bool operator<=(const iterator& other) const;
                    bool operator>(const iterator& other) const;
                    bool operator>=(const iterator& other) const;
                    bool operator==(const iterator& other) const;
                    bool operator!=(const iterator& other) const;
                    iterator& operator+=(difference_type);
                    iterator& operator-=(difference_type);
                    iterator operator+(difference_type) const;
                    iterator operator-(difference_type) const;
                    difference_type operator-(const iterator& other) const;
                    T& operator*() const;
                    T* operator->() const;


                private:
                    T* ptr;
                    friend class vector<T>;
            };



            vector();
            vector(const vector&);
            vector& operator=(const vector&);
            ~vector();

            size_type size() const;
            size_type capacity() const;
            bool empty() const;
            const T* data() const;
            const T& at(size_type) const;
            const T& operator[](size_type) const;
            const T& front() const;
            const T& back() const;

            void push_back(const T&);
            void pop_back();
            void resize(size_type);
            void resize(size_type, const T&);
            void reserve(size_type);
            void swap(vector& other);
            void clear();
            T* data();
            T& at(size_type);
            T& operator[](size_type);
            T& front();
            T& back();

            vector<T>::iterator begin();
            vector<T>::iterator end();
            vector<T>::iterator erase(vector<T>::iterator it);
            vector<T>::iterator erase(vector<T>::iterator it1, vector<T>::iterator it2);
            vector<T>::iterator insert(vector<T>::iterator it, const T& v);


        
        private:
            size_t _size;
            size_t _capacity;
            T* _data;

            void resizeArray(size_t n);
    };


    template <typename T>
    void vector<T>::resizeArray(size_t n) {
        if (n == _capacity) {
            return;
        }

        T* temp = new T[n];
        for (size_t i = 0; i < _size; ++i) {
            temp[i] = _data[i];
        }
        delete[] _data;
        _data = temp;
        _capacity = n;
    }


    template <typename T>
    vector<T>::vector() {
        this->_size = 0;
        this->_capacity = 4;
        this->_data = new T[_capacity];
    }

    template <typename T>
    vector<T>::vector(const vector& other)
        : _size(other._size)
        , _capacity(other._capacity)
        , _data(new T[_capacity])
        {
            std::copy(other._data, other._data + _capacity, _data);
        }


    template <typename T>
    vector<T>& vector<T>::operator=(const vector& other) {
        if (this == &other) return *this;

        delete[] _data;

        _size = other._size;
        _capacity = other._capacity;
        _data = new T(_capacity);
        std::copy(other._data, other._data + _capacity, _data);
        
        return *this;
    }

    template <typename T>
    vector<T>::~vector() {
        delete[] _data;
    }

    template <typename T>
    size_t vector<T>::size() const {
        return _size;
    }

    template <typename T>
    size_t vector<T>::capacity() const {
        return _capacity;
    }

    template <typename T>
    bool vector<T>::empty() const {
        return _size == 0;
    }

    template <typename T>
    const T* vector<T>::data() const {
        return _data;
    }

    template <typename T>
    const T& vector<T>::at(size_t index) const {
        if (index >= size) {
            throw std::out_of_range();
        }

        return _data[index];
    }

    template <typename T>
    const T& vector<T>::operator[](size_t index) const {
        return _data[index];
    }

    template <typename T>
    const T& vector<T>::front() const {
        return _data[0];
    }

    template <typename T>
    const T& vector<T>::back() const {
        return _data[_size - 1];
    }

    template <typename T>
    void vector<T>::push_back(const T& item) {
        if (_size == _capacity) {
            vector<T>::resizeArray( _capacity * 2);
        }

        _data[_size] = item;
        _size += 1;
    }

    template <typename T>
    void vector<T>::pop_back() {
        if (_size == 0) {
            return;
        }
        
        _data[_size - 1].~T();
        _size -= 1;

        double usageRatio = (double) _size / _capacity;

        if (usageRatio < 0.25) {
            resizeArray(_capacity / 2 + 1);
        }
    }

    template <typename T>
    void vector<T>::resize(size_t count) {
        if (_size == count) {
            return;
        } else if (_size > count) {
            while (_size != count) {
                pop_back();
            }
        } else {
            while (_size != count) {
                T item;
                push_back(item);
            }
        }
    }

    template <typename T>
    void vector<T>::resize(size_t count, const T& value) {
        if (_size == count) {
            return;
        } else if (_size > count) {
            while (_size != count) {
                pop_back();
            }
        } else {
            while (_size != count) {
                T item = value;
                push_back(item);
            }
        }    
    }

    template <typename T>
    void vector<T>::reserve(size_t len) {
        if (len < _capacity) {
            return;
        }
        resizeArray(len);
    }

    template <typename T>
    void vector<T>::swap(vector& other) {
        size_t temp_size = this->_size;
        size_t temp_capacity = this->_capacity;
        T* temp_data = this->_data;

        this->_size = other._size;
        this->_capacity = other._capacity;
        this->_data = other._data;

        other._size = temp_size;
        other._capacity = temp_capacity;
        other._data = temp_data;
    }

    template <typename T>
    void vector<T>::clear() {
        _size = 0;
    }

    template <typename T>
    T* vector<T>::data() {
        return _data;
    }

    template <typename T>
    T& vector<T>::at(size_t index) {
        if (index >= _size) {
            throw std::out_of_range("Out of range.");
        }

        return _data[index];
    }

    template <typename T>
    T& vector<T>::operator[](size_t index) {
        return _data[index];
    }

    template <typename T>
    T& vector<T>::front() {
        return _data[0];
    }

    template <typename T>
    T& vector<T>::back() {
        return _data[_size - 1];
    }

    template <typename T>
    typename student_std::vector<T>::iterator
    vector<T>::begin() {
        return vector<T>::iterator(_data);
    }

    template <typename T>
    typename student_std::vector<T>::iterator 
    vector<T>::end() {
        T* last = _data + _size;
        return vector<T>::iterator(last);
    }

    template <typename T>
    typename student_std::vector<T>::iterator 
    vector<T>::erase(vector<T>::iterator it) {
        if (it == end()) {
            return end();
        }

        if (it == end() - 1) {
            _size -= 1;
            it.ptr->~T();
            return end();
        }

        for (auto current = it; current != end() - 1; ++current) {
            *current = *(current + 1);
        }

        _data[_size - 1].~T();
        _size -= 1;

        return it;
    }

    template <typename T>
    typename student_std::vector<T>::iterator 
    vector<T>::erase(vector<T>::iterator it1, vector<T>::iterator it2) {
        std::ptrdiff_t diff = it2 - it1;
        if (diff <= 0) {
            return it2;
        }
        vector<T>::iterator src = it2;
        vector<T>::iterator des = it1;
        for (auto current = des; src != end(); ++current, ++src) {
            *current = *src;
        }
        T* new_end = _data + (_size - diff);
        T* old_end = _data + _size;

        for (T* p = new_end; p != old_end; ++p) {
            p->~T();
        }

        _size -= diff;
        return it1;
    }

    template <typename T>
    typename student_std::vector<T>::iterator 
    vector<T>::insert(vector<T>::iterator it, const T& v) {
        std::ptrdiff_t index = it - begin();
        if (_size == _capacity) {
            vector<T>::resizeArray(_capacity * 2);
            it = vector<T>::iterator(_data + index);
        }
        for (size_t i = _size; i > index; --i) {
            _data[i] = _data[i - 1];
        }
        _data[index] = v;
        _size += 1;
        
        return vector<T>::iterator(_data + index);
    }

    
    template <typename T>
    vector<T>::iterator::iterator(): ptr(nullptr) {}

    template <typename T>
    vector<T>::iterator::iterator(T* p): ptr(p) {}

    template <typename T>
    vector<T>::iterator::iterator(const vector<T>::iterator& other): ptr(other.ptr) {}

    template <typename T>
    typename student_std::vector<T>::iterator& 
    vector<T>::iterator::operator=(const vector<T>::iterator& other) {
        if (this != &other) {
            ptr = other.ptr;
        }
        return *this;
    }

    template <typename T>
    vector<T>::iterator::~iterator() {}

    template <typename T>
    typename student_std::vector<T>::iterator& 
    vector<T>::iterator::operator++() {
        ++ptr;
        return *this;
    }

    template <typename T>
    typename student_std::vector<T>::iterator& 
    vector<T>::iterator::operator--() {
        --ptr;
        return *this;
    }

    template <typename T>
    typename student_std::vector<T>::iterator 
    vector<T>::iterator::operator++(int) {
        auto temp = *this;
        ++(*this);
        return temp;
    }

    template <typename T>
    typename student_std::vector<T>::iterator 
    vector<T>::iterator::operator--(int) {
        auto temp = *this;
        --(*this);
        return temp;
    }

    template <typename T>
    bool vector<T>::iterator::operator<(const vector<T>::iterator& other) const {
        return (other - *this > 0);
    }

    template <typename T>
    bool vector<T>::iterator::operator<=(const vector<T>::iterator& other) const {
        return (other - *this >= 0);
    }

    template <typename T>
    bool vector<T>::iterator::operator>(const vector<T>::iterator& other) const {
        return (other - *this < 0);
    }
    
    template <typename T>
    bool vector<T>::iterator::operator>=(const vector<T>::iterator& other) const {
        return (other - *this <= 0);
    }

    template <typename T>
    bool vector<T>::iterator::operator==(const vector<T>::iterator& other) const {
        return this->ptr == other.ptr;
    }

    template <typename T>
    bool vector<T>::iterator::operator!=(const vector<T>::iterator& other) const {
        return this->ptr != other.ptr;
    }

    template <typename T>
    typename student_std::vector<T>::iterator& 
    vector<T>::iterator::operator+=(std::ptrdiff_t n) {
        ptr += n;
        return *this;
    }

    template <typename T>
    typename student_std::vector<T>::iterator& 
    vector<T>::iterator::operator-=(std::ptrdiff_t n) {
        ptr -= n;
        return *this;
    }

    template <typename T>
    typename student_std::vector<T>::iterator 
    vector<T>::iterator::operator+(std::ptrdiff_t n) const{
        T* sum = ptr + n;
        auto it = vector<T>::iterator(sum);
        return it;
    }

    template <typename T>
    typename student_std::vector<T>::iterator 
    vector<T>::iterator::operator-(std::ptrdiff_t n) const{
        T* sum = ptr - n;
        auto it = vector<T>::iterator(sum);
        return it;
    }

    template <typename T>
    std::ptrdiff_t vector<T>::iterator::operator-(const iterator& other) const {
        return ptr - other.ptr;
    }

    template <typename T>
    T& vector<T>::iterator::operator*() const {
        return *ptr;
    }

    template <typename T>
    T* vector<T>::iterator::operator->() const {
        return ptr;
    }

    
}