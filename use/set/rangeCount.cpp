#include <iostream>
#include <set>
#include <cassert>

int rangeCount(const std::set<int>& s, int low, int high) {
    if (low > high) {
        return 0;
    }
    auto first = s.lower_bound(low);
    auto last = s.upper_bound(high);
    int count = 0;
    while (first != last) {
        count++;
        first++;
    }
    return count;
}

void test() {
    std::set<int> s = {1, 3, 5, 7, 9, 11, 13, 15};

    assert(rangeCount(s, 5, 11) == 4);
    assert(rangeCount(s, 1, 15) == 8);
    assert(rangeCount(s, 2, 4) == 1);
    assert(rangeCount(s, 20, 30) == 0);
    assert(rangeCount(s, 5, 5) == 1);
    assert(rangeCount({}, 1, 10) == 0);
    assert(rangeCount(s, 10, 5) == 0);
}

int main() {
    test();
    return 0;
}