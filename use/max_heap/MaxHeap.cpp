#include <iostream>
#include <vector>
#include <algorithm>
#include <stdexcept>

template <typename T>
class MaxHeap {
private:
    std::vector<T> heap;

    size_t parent(size_t i) const {
        return (i - 1) / 2;
    }

    size_t leftChild(size_t i) const {
        return 2 * i + 1;
    }

    size_t rightChild(size_t i) const {
        return 2 * i + 2;
    }

    void siftUp(size_t i) {
        while (i > 0 && heap[parent(i)] < heap[i]) {
            std::swap(heap[i], heap[parent(i)]);
            i = parent(i);
        }
    }

    void siftDown(size_t i) {
        while (leftChild(i) < heap.size()) {
            size_t largest = leftChild(i);
            size_t right = rightChild(i);

            if (right < heap.size() && heap[largest] < heap[right]) {
                largest = right;
            }

            if (!(heap[i] < heap[largest])) {
                break;
            }

            std::swap(heap[i], heap[largest]);
            i = largest;
        }
    }

public:
    MaxHeap() = default;

    MaxHeap(const std::vector<T>& data) : heap(data) {
        for (size_t i = heap.size() / 2; i > 0; --i) {
            siftDown(i - 1);
        }
    }

    void push(const T& value) {
        heap.push_back(value);
        siftUp(heap.size() - 1);
    }

    void pop() {
        if (heap.empty()) {
            return;
        }

        heap[0] = heap.back();
        heap.pop_back();

        if (!heap.empty()) {
            siftDown(0);
        }
    }

    const T& top() const {
        if (heap.empty()) {
            throw std::out_of_range("Heap is empty");
        }

        return heap[0];
    }

    size_t size() const {
        return heap.size();
    }

    bool empty() const {
        return heap.empty();
    }

    void clear() {
        heap.clear();
    }

    static bool isHeap(const std::vector<T>& data) {
        for (size_t i = 1; i < data.size(); ++i) {
            if (data[(i - 1) / 2] < data[i]) {
                return false;
            }
        }

        return true;
    }
};

int main() {
    MaxHeap<int> heap;

    heap.push(10);
    heap.push(30);
    heap.push(20);

    std::cout << heap.top() << std::endl;

    heap.pop();

    std::cout << heap.top() << std::endl;
    std::cout << heap.size() << std::endl;

    heap.clear();

    std::cout << heap.empty() << std::endl;

    std::vector<int> data = {4, 10, 3, 5, 1};
    MaxHeap<int> heap2(data);

    std::cout << heap2.top() << std::endl;

    std::vector<int> valid = {50, 30, 20, 10, 5};
    std::vector<int> invalid = {10, 30, 20, 50, 5};

    std::cout << MaxHeap<int>::isHeap(valid) << std::endl;
    std::cout << MaxHeap<int>::isHeap(invalid) << std::endl;

    return 0;
}
