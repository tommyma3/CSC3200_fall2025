#pragma once

#include <iterator>


namespace student_std {
    template <typename Key, typename Comp = std::less<Key>>
    class avl_tree {
        class avl_node {
        public:
            using size_type = std::size_t;

            avl_node(Key k);

            Key const& value() const;                                    //0(1)
            avl_node const* parent() const;                              //0(1)
            avl_node const* left() const;                                //0(1)
            avl_node const* right() const;                               //0(1)
            // Must return the number of nodes in the subtree
            // that has this node as root.
            size_type size() const { return m_size; }                    //0(1)
            std::ptrdiff_t height() const { return m_height; }           //0(1)
        private:
            friend class avl_tree<Key, Comp>;
            size_type m_size;      // Must be maintained.
            std::ptrdiff_t m_height; // Must be maintained.
            
            avl_node* _left;
            avl_node* _right;
            avl_node* _parent;
            Key _key;
        };

        class iterator {
        public:
            using value_type = avl_node;
            using reference = value_type const&;
            using pointer = value_type const*;
            using difference_type = std::ptrdiff_t;
            using iterator_category = std::bidirectional_iterator_tag;
            iterator(pointer node = nullptr);
            iterator& operator++();                                       //0(log n)
            iterator operator++(int);                                     //0(log n)
            iterator& operator--();                                       //0(log n)
            iterator operator--(int);                                     //0(log n)
            reference operator*() const;                                  //0(1)
            pointer operator->() const;                                   //0(1)
        private:
            pointer _p;

            void find_successor_root() {
                if (_p == nullptr) return;
                _p = (*_p).right();
                while(_p != nullptr && (*_p).left() != nullptr) {
                    _p = (*_p).left();
                }
            }

            void find_successor_parent() {
                const pointer ptr_parent = (*_p).parent();
                if (ptr_parent == nullptr || (*ptr_parent).left() == _p) {
                    _p = ptr_parent;
                    return;
                }
                _p = ptr_parent;
                find_successor_parent();
            }

            void find_successor() {
                if ((*_p).right() == nullptr) {
                    find_successor_parent();
                } else {
                    find_successor_root();
                }
            }

            void find_predecessor_root() {
                if (_p == nullptr) return;
                _p = (*_p).left();
                while(_p != nullptr && (*_p).right() != nullptr) {
                    _p = (*_p).right();
                }
            }

            void find_predecessor_parent() {
                const pointer ptr_parent = (*_p).parent();
                if (ptr_parent == nullptr || (*ptr_parent).right() == _p) {
                    _p = ptr_parent;
                    return;
                }
                _p = ptr_parent;
                find_predecessor_parent();
            }

            void find_predecessor() {
                if ((*_p).left() == nullptr) {
                    find_predecessor_parent();
                } else {
                    find_predecessor_root();
                }
            }
        };

    public:
        using key_type = Key;
        using node_type = avl_node;
        using size_type = std::size_t;
        using comparison = Comp;
        using const_iterator = iterator;
        avl_tree();
        ~avl_tree();
        iterator insert(Key const&);                                      //0(log n)
        iterator erase(Key const&);                                       //0(log n)
        iterator find(Key const&) const;                                  //0(log n)
        bool contains(Key const&) const;                                  //0(log n)
        size_type size() const;                                           //0(1)
        std::ptrdiff_t height() const;                                    //0(1)
        iterator begin();                                                 //0(log n), returns node with minimal key
        iterator end() const;                                             //returns iterator(nullptr)
        // returns iterator to root node or end() if empty.
        iterator root() const;                                            //0(1)
    private:
        friend class avl_node;
        friend class iterator;

        avl_node* _root;

        void _deleteTree(avl_node* node) {
            if (node == nullptr) return;
            _deleteTree(node->_left);
            _deleteTree(node->_right);
            delete node;
        }

        avl_node* _insert(Key const&, avl_node*);

        std::ptrdiff_t _height(avl_node* node) {
            if (node == nullptr) {
                return -1;
            }
            return node->height();
        }

        std::ptrdiff_t _balanceFactor(avl_node* node) {
            if (node == nullptr) {
                return 0;
            }
            return _height(node->_left) - _height(node->_right);
        }

        std::ptrdiff_t max(std::ptrdiff_t a, std::ptrdiff_t b) {
            if (a > b) {
                return a;
            } else {
                return b;
            }
        }

        void update_hs(avl_node* current) {
            if (current == nullptr) return;
            current->m_height = 1 + max(_height(current->_left), _height(current->_right));
            size_t left_size = (current->_left != nullptr) ? current->_left->m_size : 0;
            size_t right_size = (current->_right != nullptr) ? current->_right->m_size : 0;
            current->m_size = 1 + left_size + right_size;
        }

        avl_node* _rightRotate(avl_node* node) {
            avl_node* x = node->_left;
            avl_node* x_r = x->_right;
            avl_node* p = node->_parent;

            x->_right = node;
            node->_left = x_r;

            if (x_r != nullptr) {
                x_r->_parent = node;
            }

            x->_parent = p;
            node->_parent = x;

            if (p != nullptr) {
                if (p->_left == node) {
                    p->_left = x;
                } else {
                    p->_right = x;
                }
            }

            update_hs(node);
            update_hs(x);
            return x;
        }

        avl_node* _leftRotate(avl_node* node) {
            avl_node* x = node->_right;
            avl_node* x_l = x->_left;
            avl_node* p = node->_parent;

            x->_left = node;
            node->_right = x_l;

            if (x_l != nullptr) {
                x_l->_parent = node;
            } 

            x->_parent = p;
            node->_parent = x;
            
            if (p != nullptr) {
                if (p->_left == node) {
                    p->_left = x;
                } else {
                    p->_right = x;
                }
            }

            update_hs(node);
            update_hs(x);
            return x;
        }

        void balanceTree(avl_node* node) {
            avl_node* current = node;

            while (current != nullptr) {
                update_hs(current);
                
                std::ptrdiff_t bf = _balanceFactor(current);
                avl_node* new_current = current;
                
                if (bf > 1) {
                    if (_balanceFactor(current->_left) >= 0) {
                        new_current = _rightRotate(current);
                    } else {
                        current->_left = _leftRotate(current->_left);
                        new_current = _rightRotate(current);
                    }
                } else if (bf < -1) {
                    if (_balanceFactor(current->_right) <= 0) {
                        new_current = _leftRotate(current);
                    } else {
                        current->_right = _rightRotate(current->_right);
                        new_current = _leftRotate(current);
                    }
                }
                
                if (new_current->_parent == nullptr) {
                    _root = new_current;
                }
                
                current = new_current->_parent;
            }
        }
    };


    template<typename Key, typename Comp>
    avl_tree<Key, Comp>::avl_node::avl_node(Key k)
        : m_size(1)
        , m_height(0)
        , _left(nullptr)
        , _right(nullptr)
        , _parent(nullptr)
        , _key(k) {}

    template<typename Key, typename Comp>
    const Key& avl_tree<Key, Comp>::avl_node::value() const {
        return _key;
    }

    template<typename Key, typename Comp>
    typename avl_tree<Key, Comp>::avl_node const* avl_tree<Key, Comp>::avl_node::parent() const {
        return _parent;
    }

    template<typename Key, typename Comp>
    typename avl_tree<Key, Comp>::avl_node const* avl_tree<Key, Comp>::avl_node::left() const {
        return _left;
    }

    template<typename Key, typename Comp>
    typename avl_tree<Key, Comp>::avl_node const* avl_tree<Key, Comp>::avl_node::right() const {
        return _right;
    }

    template<typename Key, typename Comp>
    avl_tree<Key, Comp>::iterator::iterator(typename avl_tree<Key, Comp>::iterator::pointer node): _p(node) {
        
    }

    template<typename Key, typename Comp>
    typename avl_tree<Key, Comp>::iterator& avl_tree<Key, Comp>::iterator::operator++() {
        if (_p == nullptr) {
            return *this;
        }
        find_successor();
        return *this;
    }

    template<typename Key, typename Comp>
    typename avl_tree<Key, Comp>::iterator avl_tree<Key, Comp>::iterator::operator++(int) {
        auto copy = *this;
        ++(*this);
        return copy;
    }

    template<typename Key, typename Comp>
    typename avl_tree<Key, Comp>::iterator& avl_tree<Key, Comp>::iterator::operator--() {
        if (_p == nullptr) {
            return *this;
        }
        find_predecessor();
        return *this;
    }

    template<typename Key, typename Comp>
    typename avl_tree<Key, Comp>::iterator avl_tree<Key, Comp>::iterator::operator--(int) {
        auto copy = *this;
        --(*this);
        return copy;
    }

    template<typename Key, typename Comp>
    typename avl_tree<Key, Comp>::iterator::reference avl_tree<Key, Comp>::iterator::operator*() const {
        return *_p;
    }

    template<typename Key, typename Comp>
    typename avl_tree<Key, Comp>::iterator::pointer avl_tree<Key, Comp>::iterator::operator->() const {
        return _p;
    }

    template<typename Key, typename Comp>
    avl_tree<Key, Comp>::avl_tree() : _root(nullptr) {
    }

    template<typename Key, typename Comp>
    avl_tree<Key, Comp>::~avl_tree() {
        _deleteTree(_root);
    }

    template<typename Key, typename Comp>
    typename avl_tree<Key, Comp>::iterator avl_tree<Key, Comp>::insert(const Key& key) {
        avl_tree<Key, Comp>::avl_node* n = _insert(key, _root);
        return avl_tree<Key, Comp>::iterator(n);
    }

    template<typename Key, typename Comp>
    typename avl_tree<Key, Comp>::avl_node* avl_tree<Key, Comp>::_insert(const Key& key, avl_tree<Key, Comp>::avl_node* rt) {
        Comp compare;
        
        if (rt == nullptr) {
            _root = new avl_tree<Key, Comp>::avl_node(key);
            return _root;
        }
        
        avl_tree<Key, Comp>::avl_node* current = rt;
        avl_tree<Key, Comp>::avl_node* parent = nullptr;
        bool is_left = false;
        
        while (current != nullptr) {
            parent = current;
            if (compare(key, current->value())) {
                current = current->_left;
                is_left = true;
            } else {
                current = current->_right;
                is_left = false;
            }
        }
        
        avl_tree<Key, Comp>::avl_node* new_node = new avl_tree<Key, Comp>::avl_node(key);
        new_node->_parent = parent;
        
        if (is_left) {
            parent->_left = new_node;
        } else {
            parent->_right = new_node;
        }
        
        balanceTree(new_node);
        return new_node;
    }

    template<typename Key, typename Comp>
    typename avl_tree<Key, Comp>::iterator avl_tree<Key, Comp>::erase(const Key& key) {
        avl_tree<Key, Comp>::iterator node_it = find(key);

        if (node_it.operator->() == nullptr) {
            return end();
        }

        avl_node* node = const_cast<avl_node*>(node_it.operator->());
        avl_node* parent = node->_parent;
        avl_node* balance_start = parent;

        avl_tree<Key, Comp>::iterator next_it = node_it;
        ++next_it;

        if (node->_left != nullptr && node->_right != nullptr) {
            avl_tree<Key, Comp>::iterator pred_it = node_it;
            --pred_it;
            avl_node* pred = const_cast<avl_node*>(pred_it.operator->());
            
            node->_key = pred->_key;
            
            node = pred;
            parent = node->_parent;
            balance_start = parent;
        }

        avl_node* child;
        if (node->_left != nullptr) {
            child = node->_left;
        } else {
            child = node->_right;
        }

        if (parent == nullptr) {
            _root = child;
            if (child != nullptr) {
                child->_parent = nullptr;
            }
        } else {
            if (parent->_left == node) {
                parent->_left = child;
            } else {
                parent->_right = child;
            }
            if (child != nullptr) {
                child->_parent = parent;
            }
        }

        delete node;

        if (balance_start != nullptr) {
            avl_node* current = balance_start;
            while (current != nullptr) {
                update_hs(current);
                
                std::ptrdiff_t bf = _balanceFactor(current);
                avl_node* new_current = current;
                
                if (bf > 1) {
                    if (_balanceFactor(current->_left) >= 0) {
                        new_current = _rightRotate(current);
                    } else {
                        current->_left = _leftRotate(current->_left);
                        new_current = _rightRotate(current);
                    }
                } else if (bf < -1) {
                    if (_balanceFactor(current->_right) <= 0) {
                        new_current = _leftRotate(current);
                    } else {
                        current->_right = _rightRotate(current->_right);
                        new_current = _leftRotate(current);
                    }
                }
                
                if (new_current->_parent == nullptr) {
                    _root = new_current;
                }
                
                current = new_current->_parent;
            }
        } else if (_root != nullptr) {
            update_hs(_root);
        }

        return next_it;
    }

    template<typename Key, typename Comp>
    typename avl_tree<Key, Comp>::iterator avl_tree<Key, Comp>::find(const Key& key) const {
        const avl_tree<Key, Comp>::avl_node* current = _root;

        Comp compare;

        while(current != nullptr) {
            if (current->value() == key) {
                return avl_tree<Key, Comp>::iterator(current);
            } else {
                if (compare(key, current->value())) {
                    current = current->left();
                } else {
                    current = current->right();
                }
            }
        }
        return avl_tree<Key, Comp>::iterator(nullptr);
    }

    template<typename Key, typename Comp>
    bool avl_tree<Key, Comp>::contains(const Key& key) const {
        const avl_tree<Key, Comp>::avl_node* current = _root;

        Comp compare;

        while(current != nullptr) {
            if (current->value() == key) {
                return true;
            } else {
                if (compare(key, current->value())) {
                    current = current->left();
                } else {
                    current = current->right();
                }
            }
        }
        return false;
    }

    template<typename Key, typename Comp>
    size_t avl_tree<Key, Comp>::size() const {
        if (_root == nullptr) return 0;
        return _root->size();
    }

    template<typename Key, typename Comp>
    std::ptrdiff_t avl_tree<Key, Comp>::height() const {
        if (_root == nullptr) return -1;
        return _root->height();
    }

    template<typename Key, typename Comp>
    typename avl_tree<Key, Comp>::iterator avl_tree<Key, Comp>::begin() {      
        const avl_tree<Key, Comp>::avl_node* _p = _root;
        
        while(_p != nullptr && (*_p).left() != nullptr) {
            _p = (*_p).left();
        }
        return avl_tree<Key, Comp>::iterator(_p);
    }

    template<typename Key, typename Comp>
    typename avl_tree<Key, Comp>::iterator avl_tree<Key, Comp>::end() const {
        return avl_tree<Key, Comp>::iterator(nullptr);
    }

    template<typename Key, typename Comp>
    typename avl_tree<Key, Comp>::iterator avl_tree<Key, Comp>::root() const {
        return avl_tree<Key, Comp>::iterator(_root);
    }

}
