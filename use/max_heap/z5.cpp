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

void pop(std::vector<int>& heap) {
    if (heap.empty()) {
        return;
    }
    heap[0] = heap.back();
    heap.pop_back();
    if (!heap.empty()) {
        siftDown(heap, 0);
    }
}

void test() {
    std::vector<int> heap = {30, 10, 20};

    pop(heap);
    assert((heap == std::vector<int>{20, 10}));

    pop(heap);
    assert(heap[0] == 10);

    pop(heap);
    assert(heap.empty());

    pop(heap);
    assert(heap.empty());
}

int main() {
    test();
    return 0;
}