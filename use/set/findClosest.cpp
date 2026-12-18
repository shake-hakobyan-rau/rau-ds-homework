#include <set>
#include <iostream>
#include <cassert>
#include <cmath>
#include <iterator>

int findClosest(const std::set<int>& s, int target) {
    if (s.empty()) {
        return -1;
    }

    auto it = s.lower_bound(target);

    if (it == s.begin()) {
        return *it;
    }
    if (it == s.end()) {
        return *std::prev(it);
    }

    int upper = *it;
    int lower = *std::prev(it);

    if (std::abs(target - lower) <= std::abs(upper - target)) {
        return lower;
    }
    return upper;
}

int main() {
    std::set<int> s = {1, 5, 10, 15, 20};
    assert(findClosest(s, 12) == 10);
    assert(findClosest(s, 13) == 15);
    assert(findClosest(s, 10) == 10);
    assert(findClosest(s, -5) == 1);
    assert(findClosest(s, 100) == 20);
    assert(findClosest({}, 10) == -1);

    std::cout << "findClosest passed!" << std::endl;
    return 0;
}
