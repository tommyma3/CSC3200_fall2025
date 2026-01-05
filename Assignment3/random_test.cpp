#include <iostream>
#include <queue>    // For std::priority_queue
#include <vector>
#include <random>
#include <ctime>
#include <utility>  // For std::swap
#include <stdexcept> // For std::runtime_error

// Include your implementation
#include "student_priority_queue.h" 

/**
 * @brief Compares a student_std::priority_queue and a std::priority_queue.
 *
 * This function makes copies of the queues and drains them, comparing each element.
 * This is a "deep" comparison of their contents.
 * @param student_q The student's priority queue instance.
 * @param std_q The standard library's priority queue instance.
 * @return True if they contain the same elements in the same priority order, false otherwise.
 */
bool are_queues_functionally_equal(student_std::priority_queue<int> student_q, std::priority_queue<int> std_q) {
    if (student_q.size() != std_q.size()) {
        std::cerr << "[HELPER-FAILURE] Size mismatch. Student: "
                  << student_q.size() << ", Std: " << std_q.size() << std::endl;
        return false;
    }

    while (!std_q.empty()) {
        if (student_q.top() != std_q.top()) {
            std::cerr << "[HELPER-FAILURE] Top mismatch. Student: "
                      << student_q.top() << ", Std: " << std_q.top() << std::endl;
            return false;
        }
        student_q.pop();
        std_q.pop();
    }
    return true;
}

/**
 * @brief Runs a suite of randomized tests against the priority_queue implementation.
 */
void run_randomized_tests() {
    // 1. Setup random number generation
    std::random_device rd;
    std::mt19937 gen(rd());
    // Distribution for operations: push (0,1,2), pop(3), top(4), copy/assign(5), swap(6)
    std::uniform_int_distribution<> op_dist(0, 6); 
    std::uniform_int_distribution<> val_dist(-10000, 10000);

    // 2. Instantiate queues
    student_std::priority_queue<int> student_pq;
    std::priority_queue<int> std_pq;

    const int NUM_OPERATIONS = 50000;
    std::cout << "Starting randomized test with " << NUM_OPERATIONS << " operations...\n";

    // 3. Main test loop
    for (int i = 0; i < NUM_OPERATIONS; ++i) {
        int operation = op_dist(gen);

        if (i > 0 && i % 10000 == 0) {
            std::cout << "  ... completed " << i << " operations." << std::endl;
        }

        // Give push a higher probability to ensure the queue has elements
        if (operation <= 2) { 
            int value_to_push = val_dist(gen);
            student_pq.push(value_to_push);
            std_pq.push(value_to_push);
        } else if (operation == 3) { // Pop
            if (!student_pq.empty()) { // Check ensures we don't pop from empty
                student_pq.pop();
                std_pq.pop();
            }
        } else if (operation == 4) { // Top
             if (!student_pq.empty()) {
                if (student_pq.top() != std_pq.top()) {
                    throw std::runtime_error("Mismatch on top()");
                }
             }
        } else if (operation == 5) { // Test copy and assignment
            if (!student_pq.empty()) {
                student_std::priority_queue<int> student_pq_copy(student_pq);
                if (!are_queues_functionally_equal(student_pq_copy, std_pq)) {
                    throw std::runtime_error("Mismatch after copy construction");
                }
                student_std::priority_queue<int> student_pq_assign;
                student_pq_assign = student_pq;
                if (!are_queues_functionally_equal(student_pq_assign, std_pq)) {
                     throw std::runtime_error("Mismatch after assignment");
                }
            }
        } else if (operation == 6) { // Test swap
            student_std::priority_queue<int> student_other;
            std::priority_queue<int> std_other;
            for (int j = 0; j < 10; ++j) {
                int val = val_dist(gen);
                student_other.push(val);
                std_other.push(val);
            }
            student_pq.swap(student_other);
            std_pq.swap(std_other); // std::priority_queue doesn't have a member swap, use std::swap
            
            if (!are_queues_functionally_equal(student_pq, std_pq)) {
                throw std::runtime_error("Mismatch after swap (original queue)");
            }
        }

        // 4. Verify state consistency after EVERY operation
        if (student_pq.size() != std_pq.size()) {
            throw std::runtime_error("Mismatch on size()");
        }
        if (student_pq.empty() != std_pq.empty()) {
            throw std::runtime_error("Mismatch on empty()");
        }
    }

    std::cout << "  ... completed " << NUM_OPERATIONS << " operations." << std::endl;

    // 5. Final verification: Drain both queues and ensure all elements match
    std::cout << "\nRandomized operations test passed. Draining queues to confirm final state...\n";
    if (!are_queues_functionally_equal(student_pq, std_pq)) {
        throw std::runtime_error("Final state of queues do not match after all operations.");
    }

    std::cout << "\n[SUCCESS] All tests passed!" << std::endl;
}

int main() {
    try {
        run_randomized_tests();
    } catch (const std::exception& e) {
        std::cerr << "\n[FAILURE] A test failed with an exception: " << e.what() << std::endl;
        return 1; // Indicate failure
    } catch (...) {
        std::cerr << "\n[FAILURE] An unknown exception occurred during testing." << std::endl;
        return 1; // Indicate failure
    }
    return 0; // Indicate success
}
