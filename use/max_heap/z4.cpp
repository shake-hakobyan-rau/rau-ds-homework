#include <iostream>
#include <vector>
#include <cassert>
#include <algorithm>

void siftUp(std::vector<int>& heap, size_t i) {
    while (i > 0) {
        size_t p = (i - 1) / 2;
        if (heap[i] <= heap[p]) {
            break;
        }
        std::swap(heap[i], heap[p]);
        i = p;
    }
}

void push(std::vector<int>& heap, int value) {
    heap.push_back(value);
    siftUp(heap, heap.size() - 1);
}

void test() {
    std::vector<int> heap;

    push(heap, 10);
    assert(heap[0] == 10);

    push(heap, 30);
    assert(heap[0] == 30);

    push(heap, 20);
    assert((heap == std::vector<int>{30, 10, 20}));

    push(heap, 50);
    assert((heap == std::vector<int>{50, 30, 20, 10}));
}

int main() {
    test();
    return 0;
}