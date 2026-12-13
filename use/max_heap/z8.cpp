#include <iostream>
#include <vector>
#include <cassert>

bool isHeap(const std::vector<int>& heap) {
    for (size_t i = 1; i < heap.size(); i++) {
        size_t p = (i - 1) / 2;
        if (heap[i] > heap[p]) {
            return false;
        }
    }

    return true;
}

void test() {
    assert(isHeap({50, 30, 20, 10, 5}) == true);
    assert(isHeap({10, 30, 20, 50, 5}) == false);
    assert(isHeap({30, 20, 10}) == true);
    assert(isHeap({10, 20}) == false);
    assert(isHeap({5}) == true);
    assert(isHeap({}) == true);
    assert(isHeap({10, 10, 10}) == true);
}

int main() {
    test();
    return 0;
}