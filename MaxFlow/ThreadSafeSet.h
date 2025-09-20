//
//  ThreadSafeSet.h
//  MaxFlow
//
//  Created by Akshil Ahuja on 12/07/24.
//

#ifndef ThreadSafeSet_h
#define ThreadSafeSet_h

#include <thread>
#include <set>
#include <mutex>
#include <functional> // For std::function

class ThreadSafeIntSet {
private:
    std::set<int> set_;
    mutable std::mutex mutex_;

public:
    // Adds an element to the set
    void insert(int value) {
        std::lock_guard<std::mutex> lock(mutex_);
        set_.insert(value);
    }

    // Removes an element from the set
    void erase(int value) {
        std::lock_guard<std::mutex> lock(mutex_);
        set_.erase(value);
    }

    // Checks if the set contains an element
    bool contains(int value) const {
        std::lock_guard<std::mutex> lock(mutex_);
        return set_.find(value) != set_.end();
    }

    // Gets the size of the set
    size_t size() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return set_.size();
    }

    // Clears the set
    void clear() {
        std::lock_guard<std::mutex> lock(mutex_);
        set_.clear();
    }

    // Traversal with a function object
    void traverse(const std::function<void(int)>& func) const {
        std::lock_guard<std::mutex> lock(mutex_);
        for (const auto& item : set_) {
            func(item);
        }
    }

    // Iterator-like traversal
    std::vector<int> get_all_elements() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return std::vector<int>(set_.begin(), set_.end());
    }
};

// Helper function to insert elements
void insert_elements(ThreadSafeIntSet& ts_set, int start, int end) {
    for (int i = start; i < end; ++i) {
        ts_set.insert(i);
    }
}

#endif /* ThreadSafeSet_h */
