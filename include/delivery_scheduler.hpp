#ifndef PRIORITY_QUEUE_HPP
#define PRIORITY_QUEUE_HPP

#include <vector>
#include <memory>
#include <stdexcept>
#include <algorithm>
#include <type_traits>
#include "components.hpp"

template<typename T>
class PriorityQueue {
private:
    std::vector<std::shared_ptr<T>> heap;

    void heapifyUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;
            if (*heap[index] < *heap[parent]) {
                std::swap(heap[index], heap[parent]);
                index = parent;
            } else break;
        }
    }

    void heapifyDown(int index) {
        int n = heap.size();
        while (true) {
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int smallest = index;

            if (left < n && *heap[left] < *heap[smallest])
                smallest = left;
            if (right < n && *heap[right] < *heap[smallest])
                smallest = right;

            if (smallest != index) {
                std::swap(heap[index], heap[smallest]);
                index = smallest;
            } else break;
        }
    }

public:
    void insert(std::shared_ptr<T> val) {
        heap.push_back(val);
        heapifyUp(heap.size() - 1);
    }

    const std::shared_ptr<T>& peek() const {
        if (heap.empty())
            throw std::runtime_error("Heap is empty");
        return heap[0];
    }

    void pop() {
        if (heap.empty())
            throw std::runtime_error("Heap is empty");

        std::swap(heap[0], heap.back());
        heap.pop_back();
        if (!heap.empty()) heapifyDown(0);
    }

    void reorder() {
        for (int i = heap.size() / 2 - 1; i >= 0; --i)
            heapifyDown(i);
    }

    bool empty() const { return heap.empty(); }
    int size() const { return heap.size(); }

    // Special function for Orders
    template<typename U = T>
    typename std::enable_if<std::is_same<U, Order>::value, int>::type
    peekOrder() const {
        if (heap.empty())
            throw std::runtime_error("Heap is empty");
        return heap[0]->getID();
    }
};

#endif // PRIORITY_QUEUE_HPP
