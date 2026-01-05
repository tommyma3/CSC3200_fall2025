#pragma once

namespace student_std {

    template <typename BinaryTree>
    class inorder_iterator {
        public:
            using value_type = typename BinaryTree::value_type;
            using difference_type = std::ptrdiff_t;
            using iterator_category = std::forward_iterator_tag;
            using reference = value_type const&;
            using pointer = value_type const*;

            inorder_iterator();
            inorder_iterator(const BinaryTree*);
            inorder_iterator(const inorder_iterator&);
            inorder_iterator& operator=(const inorder_iterator&);
            ~inorder_iterator();

            bool operator==(const inorder_iterator&) const;
            bool operator!=(const inorder_iterator&) const;
            reference operator*() const;
            pointer operator->() const;
            inorder_iterator& operator++();
            inorder_iterator operator++(int);

        private:
            const BinaryTree* ptr;

            void find_successor_root() {
                if (ptr == nullptr) return;
                ptr = (*ptr).right();
                while(ptr != nullptr && (*ptr).left() != nullptr) {
                    ptr = (*ptr).left();
                }
            }

            void find_successor_parent() {
                const BinaryTree* ptr_parent = (*ptr).parent();
                if (ptr_parent == nullptr || (*ptr_parent).left() == ptr) {
                    ptr = ptr_parent;
                    return;
                }
                ptr = ptr_parent;
                find_successor_parent();
            }

            void find_successor() {
                if ((*ptr).right() == nullptr) {
                    find_successor_parent();
                } else {
                    find_successor_root();
                }
            }
            
    };

    template <typename BinaryTree>
    inorder_iterator<BinaryTree>::inorder_iterator(): ptr(nullptr) {
        
    }

    template <typename BinaryTree>
    inorder_iterator<BinaryTree>::inorder_iterator(const BinaryTree* p): ptr(p) {
        while (ptr != nullptr && (*ptr).left() != nullptr) {
            ptr = (*ptr).left();
        }
    } 

    template <typename BinaryTree>
    inorder_iterator<BinaryTree>::inorder_iterator(const inorder_iterator<BinaryTree>& other): ptr(other.ptr) {

    }

    template <typename BinaryTree>
    inorder_iterator<BinaryTree>& inorder_iterator<BinaryTree>::operator=(const inorder_iterator<BinaryTree>& other) {
        if (this != &other) {
            ptr = other.ptr;
        }
        return *this;
    }

    template <typename BinaryTree>
    inorder_iterator<BinaryTree>::~inorder_iterator() {

    }

    template <typename BinaryTree>
    bool inorder_iterator<BinaryTree>::operator==(const inorder_iterator<BinaryTree>& other) const {
        return ptr == other.ptr;
    }

    template <typename BinaryTree>
    bool inorder_iterator<BinaryTree>::operator!=(const inorder_iterator<BinaryTree>& other) const {
        return ptr != other.ptr;
    }

    template <typename BinaryTree>
    typename inorder_iterator<BinaryTree>::reference inorder_iterator<BinaryTree>::operator*() const {
        return (*ptr).value();
    }

    template <typename BinaryTree>
    typename inorder_iterator<BinaryTree>::pointer inorder_iterator<BinaryTree>::operator->() const {
        return &((*ptr).value());
    }

    template <typename BinaryTree>
    inorder_iterator<BinaryTree>& inorder_iterator<BinaryTree>::operator++() {
        if (ptr == nullptr) {
            return *this;
        }
        find_successor();
        return *this;
    }

    template <typename BinaryTree>
    inorder_iterator<BinaryTree> inorder_iterator<BinaryTree>::operator++(int) {
        auto copy = *this;
        ++(*this);
        return copy;
    }


}
