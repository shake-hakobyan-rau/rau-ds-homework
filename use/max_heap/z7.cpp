#include <iostream>
#include <vector>
#include <cassert>
#include <algorithm>

void siftDown(std::vector<int>& heap, size_t i) {
    while (2 * i + 1 < heap.size()) {
        size_t left = 2 * i + 1;
        size_t right = 2 * i + 2;
        size_t largest = left;
        if (right < heap.size() && heap[right] > heap[left]) {
            largest = right;
        }
        if (heap[i] >= heap[largest]) {
            break;
        }
        std::swap(heap[i], heap[largest]);
        i = largest;
    }
}

void heapify(std::vector<int>& heap) {
    for (int i = static_cast<int>(heap.size() / 2) - 1; i >= 0; i--) {
        siftDown(heap, i);
    }
}

void test() {
    std::vector<int> heap = {4, 10, 3, 5, 1};

    heapify(heap);

    assert((heap == std::vector<int>{10, 5, 3, 4, 1}));

    std::vector<int> heap2 = {1, 2, 3};

    heapify(heap2);

    assert((heap2 == std::vector<int>{3, 2, 1}));

    std::vector<int> heap3;

    heapify(heap3);

    assert(heap3.empty());
}

int main() {
    test();
    return 0;
}