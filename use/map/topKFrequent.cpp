#include <iostream>
#include <map>
#include <vector>
#include <algorithm>
#include <cassert>

std::vector<int> topKFrequent(const std::vector<int>& nums, int k) {
    std::map<int, int> m;
    for (int i = 0; i < nums.size(); i++) {
        m[nums[i]]++;
    }
    std::vector<std::pair<int, int>> v(m.begin(), m.end());
    std::sort(v.begin(), v.end(), [](auto a, auto b) {
        return a.second > b.second;
    });
    std::vector<int> result;
    for (int i = 0; i < k && i < v.size(); i++) {
        result.push_back(v[i].first);
    }
    return result;
}

void test() {
    assert((topKFrequent({1, 1, 1, 2, 2, 3}, 2) == std::vector<int>{1, 2}));

    assert((topKFrequent({5, 5, 5}, 1) == std::vector<int>{5}));

    assert(topKFrequent({}, 0).empty());
    assert(topKFrequent({1, 2, 3}, 0).empty());
}

int main() {
    test();
    return 0;
}