#pragma once
#include <list>

namespace student_std {
    template <typename T, typename Container = std::list<T>>
    class priority_queue {
        public:
            using container_type = Container;
            using value_type = typename Container::value_type;
            using size_type = typename Container::size_type;

            priority_queue();
            priority_queue(const priority_queue&);
            priority_queue& operator=(const priority_queue&);
            ~priority_queue();

            T const& top() const;
            void pop();
            size_type size() const;
            bool empty() const;
            void push(const T&);
            void swap(priority_queue&);

        private:
            Container queue;
            size_type _size;

            void reorder();
    };

    template <typename T, typename Container>
    void priority_queue<T, Container>::reorder() {
        if (queue.empty()) {
            return;
        }
        
        T max_item = queue.back();
        queue.pop_back();
        Container updated_queue;
        for (T item : queue) {
            if (max_item < item) {
                updated_queue.push_back(max_item);
                max_item = item;
            }
            else {
                updated_queue.push_back(item);
            }
        }
        updated_queue.push_back(max_item);
        queue = updated_queue;
    }

    template <typename T, typename Container>
    priority_queue<T, Container>::priority_queue() 
        : queue()
        , _size(0) {
    }

    template <typename T, typename Container>
    priority_queue<T, Container>::priority_queue(const priority_queue& other)
        : _size(other._size)
        , queue()
        {
            for (value_type item : other.queue) {
                this->queue.push_back(item);
            }
        }    

    template <typename T, typename Container>
    priority_queue<T, Container>& priority_queue<T, Container>::operator=(const priority_queue& other) {
        if (this == &other) {
            return *this;
        }

        this->_size = other._size;
        this->queue.clear();
        
        for (value_type item : other.queue) {
            this->queue.push_back(item);
        }
        
        return *this;
    }

    template <typename T, typename Container>
    priority_queue<T, Container>::~priority_queue() {

    }

    template <typename T, typename Container>
    T const& priority_queue<T, Container>::top() const{
        return queue.back();
    }

    template <typename T, typename Container>
    void priority_queue<T, Container>::pop() {
        if (_size == 0) {
            return;
        }

        _size -= 1;

        queue.pop_back();
        reorder();
    }

    template <typename T, typename Container>
    typename Container::size_type priority_queue<T, Container>::size() const {
        return this->_size;
    }

    template <typename T, typename Container>
    bool priority_queue<T, Container>::empty() const {
        return _size == 0;
    }

    template <typename T, typename Container>
    void priority_queue<T, Container>::push(const T& item) {
        _size += 1;
        
        if (_size == 1) {
            queue.push_back(item);
            return;
        }

        T current_max = queue.back();

        if (item < current_max) {
            queue.pop_back();
            queue.push_back(item);
            queue.push_back(current_max);
        }
        else {
            queue.push_back(item);
        }
    }

    template <typename T, typename Container>
    void priority_queue<T, Container>::swap(priority_queue& other) {
        std::swap(this->_size, other._size);
        std::swap(this->queue, other.queue);
    }


}
