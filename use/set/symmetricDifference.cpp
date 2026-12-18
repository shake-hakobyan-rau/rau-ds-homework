#include <vector>
#include <set>
#include <iostream>
#include <cassert>

std::vector<int> symmetricDifference(const std::vector<int>& arr1, const std::vector<int>& arr2) {
    std::set<int> s1(arr1.begin(), arr1.end());
    std::set<int> s2(arr2.begin(), arr2.end());
    std::vector<int> result;

    for (int x : s1) {
        if (s2.count(x) == 0) {
            result.push_back(x);
        }
    }
    for (int x : s2) {
        if (s1.count(x) == 0) {
            result.push_back(x);
        }
    }
    std::set<int> sorted_res(result.begin(), result.end());
    return std::vector<int>(sorted_res.begin(), sorted_res.end());
}

int main() {
    assert((symmetricDifference({1, 2, 3, 4}, {3, 4, 5, 6}) == std::vector<int>{1, 2, 5, 6}));
    assert((symmetricDifference({1, 2}, {1, 2}) == std::vector<int>{}));
    assert((symmetricDifference({}, {3, 1, 2}) == std::vector<int>{1, 2, 3}));
    assert((symmetricDifference({5, 1, 5}, {2, 5}) == std::vector<int>{1, 2}));

    std::cout << "symmetricDifference passed!" << std::endl;
    return 0;
}
