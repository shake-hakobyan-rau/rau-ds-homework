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

void test() {
    std::vector<int> heap = {5, 40, 20, 10, 30};

    siftDown(heap, 0);

    assert((heap == std::vector<int>{40, 30, 20, 10, 5}));

    std::vector<int> heap2 = {10, 20};

    siftDown(heap2, 0);

    assert((heap2 == std::vector<int>{20, 10}));
}

int main() {
    test();
    return 0;
}