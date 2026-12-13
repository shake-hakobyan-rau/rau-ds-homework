#include <iostream>
#include <vector>
#include <set>
#include <cassert>

std::vector<int> findMissingNumbers(const std::vector<int>& nums, int n) {
    std::set<int> s(nums.begin(), nums.end());
    std::vector<int> result;
    for (int i = 1; i <= n; i++) {
        if (s.count(i) == 0) {
            result.push_back(i);
        }
    }
    return result;
}

void test() {
    assert((findMissingNumbers({1, 3, 5, 6}, 6) == std::vector<int>{2, 4}));

    assert(findMissingNumbers({1, 2, 3}, 3).empty());

    assert((findMissingNumbers({}, 3) == std::vector<int>{1, 2, 3}));
}

int main() {
    test();
    return 0;
}