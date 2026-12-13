#include <iostream>
#include <vector>
#include <set>
#include <cassert>

std::vector<int> symmetricDifference(
    const std::vector<int>& arr1,
    const std::vector<int>& arr2) {
    std::set<int> s1(arr1.begin(), arr1.end());
    std::set<int> s2(arr2.begin(), arr2.end());
    std::set<int> result;
    for (auto it = s1.begin(); it != s1.end(); it++) {
        if (s2.count(*it) == 0) {
            result.insert(*it);
        }
    }
    for (auto it = s2.begin(); it != s2.end(); it++) {
        if (s1.count(*it) == 0) {
            result.insert(*it);
        }
    }
    return std::vector<int>(result.begin(), result.end());
}

void test() {
    assert((symmetricDifference({1, 2, 3, 4}, {3, 4, 5, 6}) == std::vector<int>{1, 2, 5, 6}));

    assert(symmetricDifference({1, 2}, {1, 2}).empty());

    assert((symmetricDifference({1, 2}, {}) == std::vector<int>{1, 2}));

    assert((symmetricDifference({1, 1, 2}, {2, 3, 3}) == std::vector<int>{1, 3}));
}

int main() {
    test();
    return 0;
}