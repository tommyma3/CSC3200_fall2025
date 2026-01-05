#pragma once
#include <functional>
#include <vector>
#include <list>

namespace student_std {

    template <typename Key, typename T, typename Hash = std::hash<Key>>
    class unordered_map {
        public:
            using key_type = Key;
            using mapped_type = T;
            using size_type = std::size_t;
            using difference_type = std::ptrdiff_t;
            using value_type = std::pair<Key, T>;
            using hasher = Hash;
            using reference = value_type&;
            using const_reference = const value_type&;

            unordered_map();
            unordered_map(const unordered_map&);
            ~unordered_map();

            std::size_t size() const;
            bool contains(Key const&) const;
            bool empty() const;
            std::size_t bucket_count() const;

            std::size_t erase(Key const&);
            void clear();
            T& operator[](Key const&);


        private:
            std::vector<std::list<value_type>> _buckets;
            Hash _hashcode;
            size_type _size;
            double _loadfactor;
            size_type _num_buckets;

            size_type floor_mod(const size_type a, const size_type b) const {
                return a % b;
            }

            void resize(size_type n) {
                std::vector<std::list<value_type>> new_buckets(n);
                this->_num_buckets = n;
                for (auto bucket : _buckets) {
                    for (auto item : bucket) {
                        size_type hash = _hashcode(item.first);
                        size_type idx = floor_mod(hash, n);
                        new_buckets[idx].push_back(item);
                    }
                }
                _buckets = std::move(new_buckets);
                _num_buckets = n;
            }
    };




    template<typename Key, typename T, typename Hash>
    unordered_map<Key, T, Hash>::unordered_map() 
        : _buckets(8)
        , _hashcode()
        , _size(0)
        , _loadfactor(2.0)
        , _num_buckets(8) {}

    template<typename Key, typename T, typename Hash>
    unordered_map<Key, T, Hash>::unordered_map(const unordered_map<Key, T, Hash>& other) 
        : _buckets(other._buckets)
        , _hashcode(other._hashcode)
        , _size(other._size)
        , _loadfactor(other._loadfactor)
        , _num_buckets(other._num_buckets) {}

    template<typename Key, typename T, typename Hash>
    unordered_map<Key, T, Hash>::~unordered_map() {

    }

    template<typename Key, typename T, typename Hash>
    std::size_t unordered_map<Key, T, Hash>::size() const {
        return _size;
    }

    template<typename Key, typename T, typename Hash>
    bool unordered_map<Key, T, Hash>::contains(const Key& key) const {
        std::size_t key_hash = _hashcode(key);
        std::size_t idx = floor_mod(key_hash, _num_buckets);
        for (std::pair<Key, T> item : _buckets[idx]) {
            if (item.first == key) {
                return true;
            }
        }
        return false;
    }

    template<typename Key, typename T, typename Hash>
    bool unordered_map<Key, T, Hash>::empty() const {
        return _size == 0;
    }

    template<typename Key, typename T, typename Hash>
    std::size_t unordered_map<Key, T, Hash>::bucket_count() const {
        return _num_buckets;
    }

    template<typename Key, typename T, typename Hash>
    std::size_t unordered_map<Key, T, Hash>::erase(const Key& key) {
        double use_rate = ((double) _size) / _num_buckets;
        if (use_rate < 1 / _loadfactor && _num_buckets > 2) {
            resize(_num_buckets / 2);
        }
        std::size_t key_hash = _hashcode(key);
        std::size_t idx = floor_mod(key_hash, _num_buckets);
        for (auto it = _buckets[idx].begin(); it != _buckets[idx].end(); ++it) {
            auto& elem = *it;
            if (elem.first == key) {
                _buckets[idx].erase(it);
                _size -= 1;
                return 1;
            }
        }
        return 0;
    }

    template<typename Key, typename T, typename Hash>
    void unordered_map<Key, T, Hash>::clear() {
        _size = 0;
        _num_buckets = 8;
        _buckets.assign(8, std::list<value_type>{});
    }

    template<typename Key, typename T, typename Hash>
    T& unordered_map<Key, T, Hash>::operator[](const Key& key) {
        if (_num_buckets == 0) {
            resize(8);
        }
        double use_rate = ((double) _size) / _num_buckets;
        if (use_rate >= _loadfactor) {
            resize(_num_buckets * 2);
        }
        std::size_t key_hash = _hashcode(key);
        std::size_t idx = floor_mod(key_hash, _num_buckets);
        for (auto it = _buckets[idx].begin(); it != _buckets[idx].end(); ++it) {
            auto& elem = *it;
            if (elem.first == key) {
                return elem.second;
            }
        }
        _buckets[idx].push_back(value_type(key, T{}));
        _size += 1;
        return _buckets[idx].back().second;
    }
}
