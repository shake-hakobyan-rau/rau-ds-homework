#include <vector>
#include <iostream>
#include <cassert>
#include <stdexcept>
#include <utility>

template <typename T>
class MaxHeap {
private:
    std::vector<T> data;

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
        while (i > 0 && data[i] > data[parent(i)]) {
            std::swap(data[i], data[parent(i)]);
            i = parent(i);
        }
    }

    void siftDown(size_t i) {
        while (leftChild(i) < data.size()) {
            size_t largest = leftChild(i);
            size_t right = rightChild(i);

            if (right < data.size() && data[right] > data[largest]) {
                largest = right;
            }

            if (data[i] >= data[largest]) {
                break;
            }

            std::swap(data[i], data[largest]);
            i = largest;
        }
    }

public:
    MaxHeap() = default;

    explicit MaxHeap(const std::vector<T>& elements) : data(elements) {
        if (data.size() <= 1) {
            return;
        }
        for (int i = static_cast<int>(data.size()) / 2 - 1; i >= 0; --i) {
            siftDown(static_cast<size_t>(i));
        }
    }

    void push(const T& value) {
        data.push_back(value);
        siftUp(data.size() - 1);
    }

    void pop() {
        if (data.empty()) {
            throw std::out_of_range("Heap is empty");
        }
        data[0] = data.back();
        data.pop_back();
        if (!data.empty()) {
            siftDown(0);
        }
    }

    const T& top() const {
        if (data.empty()) {
            throw std::out_of_range("Heap is empty");
        }
        return data[0];
    }

    size_t size() const {
        return data.size();
    }

    bool empty() const {
        return data.empty();
    }

    void clear() {
        data.clear();
    }

    static bool isHeap(const std::vector<T>& arr) {
        for (size_t i = 0; i < arr.size(); ++i) {
            size_t left = 2 * i + 1;
            size_t right = 2 * i + 2;

            if (left < arr.size() && arr[i] < arr[left]) {
                return false;
            }
            if (right < arr.size() && arr[i] < arr[right]) {
                return false;
            }
        }
        return true;
    }
};

void test_helpers() {
    MaxHeap<int> heap;
    assert(heap.empty());
    assert(heap.size() == 0);

    heap.push(10);
    heap.push(20);
    assert(!heap.empty());
    assert(heap.size() == 2);
    assert(heap.top() == 20);

    heap.clear();
    assert(heap.empty());
    assert(heap.size() == 0);
}

void test_push_pop() {
    MaxHeap<int> heap;
    heap.push(10);
    heap.push(50);
    heap.push(30);
    heap.push(5);
    heap.push(40);

    assert(heap.top() == 50);
    heap.pop();
    assert(heap.top() == 40);
    heap.pop();
    assert(heap.top() == 30);
    heap.pop();
    assert(heap.top() == 10);
    heap.pop();
    assert(heap.top() == 5); heap.pop(); assert(heap.empty());
}

void test_negatives_and_duplicates() {
    MaxHeap<int> heap;
    heap.push(-10);
    heap.push(-5);
    heap.push(-5);
    heap.push(-20);

    assert(heap.top() == -5);
    heap.pop();
    assert(heap.top() == -5);
    heap.pop();
    assert(heap.top() == -10);
    heap.pop();
    assert(heap.top() == -20);
}

void test_heapify() {
    std::vector<int> arr = {4, 10, 3, 5, 1, 15, 2};
    MaxHeap<int> heap(arr);

    assert(heap.size() == 7);
    assert(heap.top() == 15);
    heap.pop();
    assert(heap.top() == 10);
    heap.pop();
    assert(heap.top() == 5);
}

void test_is_heap() {
    std::vector<int> valid = {50, 30, 20, 10, 5};
    std::vector<int> invalid = {10, 30, 20, 50, 5};
    std::vector<int> empty_vec = {};
    std::vector<int> single = {42};

    assert(MaxHeap<int>::isHeap(valid));
    assert(!MaxHeap<int>::isHeap(invalid));
    assert(MaxHeap<int>::isHeap(empty_vec));
    assert(MaxHeap<int>::isHeap(single));
}

int main() {
    test_helpers();
    test_push_pop();
    test_negatives_and_duplicates();
    test_heapify();
    test_is_heap();

    std::cout << "All 5 MaxHeap test suites passed!" << std::endl;
    return 0;
}
