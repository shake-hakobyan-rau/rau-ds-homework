#include <iostream>
#include <vector>
#include <cassert>

const int& top(const std::vector<int>& heap) {
    return heap[0];
}

size_t size(const std::vector<int>& heap) {
    return heap.size();
}

bool empty(const std::vector<int>& heap) {
    return heap.empty();
}

void clear(std::vector<int>& heap) {
    heap.clear();
}

void test() {
    std::vector<int> heap = {50, 30, 20, 10, 5};

    assert(top(heap) == 50);
    assert(size(heap) == 5);
    assert(empty(heap) == false);

    clear(heap);

    assert(empty(heap) == true);
    assert(size(heap) == 0);
}

int main() {
    test();
    return 0;
}