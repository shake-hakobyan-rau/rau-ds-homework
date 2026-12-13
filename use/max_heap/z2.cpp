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

void test() {
    std::vector<int> heap = {50, 30, 20, 10, 40};

    siftUp(heap, 4);

    assert((heap == std::vector<int>{50, 40, 20, 10, 30}));

    std::vector<int> heap2 = {10, 20};

    siftUp(heap2, 1);

    assert((heap2 == std::vector<int>{20, 10}));
}

int main() {
    test();
    return 0;
}