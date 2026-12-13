#include <iostream>
#include <cassert>

size_t parent(size_t i) {
    return (i - 1) / 2;
}

size_t leftChild(size_t i) {
    return 2 * i + 1;
}

size_t rightChild(size_t i) {
    return 2 * i + 2;
}

void test() {
    assert(parent(1) == 0);
    assert(parent(2) == 0);
    assert(parent(4) == 1);

    assert(leftChild(0) == 1);
    assert(leftChild(1) == 3);
    assert(leftChild(2) == 5);

    assert(rightChild(0) == 2);
    assert(rightChild(1) == 4);
    assert(rightChild(2) == 6);
}

int main() {
    test();
    return 0;
}