#include <iostream>
#include <set>
#include <cassert>

int findClosest(const std::set<int>& s, int target) {
    if (s.empty()) {
        return -1;
    }
    auto it = s.lower_bound(target);
    if (it == s.begin()) {
        return *it;
    }
    if (it == s.end()) {
        return *s.rbegin();
    }
    int right = *it;
    it--;
    int left = *it;
    if (static_cast<long long>(target) - left <=
        static_cast<long long>(right) - target) {
        return left;
    }
    return right;
}

void test() {
    std::set<int> s = {1, 5, 10, 15, 20};

    assert(findClosest(s, 12) == 10);
    assert(findClosest(s, 13) == 15);
    assert(findClosest(s, 3) == 1);
    assert(findClosest(s, 0) == 1);
    assert(findClosest(s, 25) == 20);
    assert(findClosest(s, 10) == 10);
    assert(findClosest({}, 10) == -1);
}

int main() {
    test();
    return 0;
}