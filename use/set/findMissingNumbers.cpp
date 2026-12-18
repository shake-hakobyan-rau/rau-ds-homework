#include <vector>
#include <set>
#include <iostream>
#include <cassert>

std::vector<int> findMissingNumbers(const std::vector<int>& nums, int N) {
    std::set<int> present(nums.begin(), nums.end());
    std::vector<int> missing;
    for (int i = 1; i <= N; ++i) {
        if (present.count(i) == 0) {
            missing.push_back(i);
        }
    }
    return missing;
}

int main() {
    assert((findMissingNumbers({1, 3, 5, 6}, 6) == std::vector<int>{2, 4}));
    assert((findMissingNumbers({1, 2, 3}, 3) == std::vector<int>{}));
    assert((findMissingNumbers({}, 4) == std::vector<int>{1, 2, 3, 4}));
    assert((findMissingNumbers({2, 2, 4}, 4) == std::vector<int>{1, 3}));

    std::cout << "findMissingNumbers passed!" << std::endl;
    return 0;
}
