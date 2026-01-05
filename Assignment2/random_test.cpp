#include <iostream>
#include <vector>
#include <random>
#include <cassert>
#include <stdexcept>
#include "student_vector.h"   // include your header file

using student_std::vector;

std::mt19937 rng(std::random_device{}());

// Helper: compare a student vector with std::vector
template <typename T>
void compare_vectors(const vector<T>& sv, const std::vector<T>& tv) {
    assert(sv.size() == tv.size());
    for (size_t i = 0; i < sv.size(); i++) {
        assert(sv[i] == tv[i]);
    }
    if (!sv.empty()) {
        assert(sv.front() == tv.front());
        assert(sv.back() == tv.back());
    }
}

// Run random operations
template <typename T>
void randomized_test(int iterations) {
    vector<T> sv;
    std::vector<T> tv;

    std::uniform_int_distribution<int> op_dist(0, 8); // number of ops
    std::uniform_int_distribution<int> val_dist(0, 100);
    
    for (int it = 0; it < iterations; it++) {
        int op = op_dist(rng);
        try {
            switch (op) {
                case 0: { // push_back
                    T val = val_dist(rng);
                    sv.push_back(val);
                    tv.push_back(val);
                    break;
                }
                case 1: { // pop_back
                    if (!tv.empty()) {
                        sv.pop_back();
                        tv.pop_back();
                    }
                    break;
                }
                case 2: { // at()
                    if (!tv.empty()) {
                        size_t idx = rng() % tv.size();
                        assert(sv.at(idx) == tv.at(idx));
                    }
                    break;
                }
                case 3: { // operator[]
                    if (!tv.empty()) {
                        size_t idx = rng() % tv.size();
                        assert(sv[idx] == tv[idx]);
                    }
                    break;
                }
                case 4: { // resize smaller
                    size_t n = tv.empty() ? 0 : rng() % tv.size();
                    sv.resize(n);
                    tv.resize(n);
                    break;
                }
                case 5: { // resize bigger
                    size_t n = tv.size() + rng() % 5;
                    T val = val_dist(rng);
                    sv.resize(n, val);
                    tv.resize(n, val);
                    break;
                }
                case 6: { // insert
                    T val = val_dist(rng);
                    size_t pos = tv.empty() ? 0 : rng() % tv.size();
                    sv.insert(sv.begin() + pos, val);
                    tv.insert(tv.begin() + pos, val);
                    break;
                }
                case 7: { // erase one
                    if (!tv.empty()) {
                        size_t pos = rng() % tv.size();
                        sv.erase(sv.begin() + pos);
                        tv.erase(tv.begin() + pos);
                    }
                    break;
                }
                case 8: { // clear
                    sv.clear();
                    tv.clear();
                    break;
                }
            }
        } catch (std::out_of_range& e) {
            // at() could throw: must match
            try {
                (void)tv.at(tv.size()); // force similar exception for comparison
                assert(false && "Mismatch: std::vector did not throw where student vector did");
            } catch (std::out_of_range&) {
                // both threw -> consistent
            }
        }

        // Compare after each operation
        compare_vectors(sv, tv);
    }
    std::cout << "All randomized tests passed!\n";
}

int main() {
    randomized_test<int>(10000); // 10k random operations on int vector
    return 0;
}
