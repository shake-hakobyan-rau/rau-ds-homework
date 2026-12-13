#include <iostream>
#include <vector>
#include <map>
#include <algorithm>
#include <utility>

std::vector<int> topKFrequent(
    const std::vector<int>& nums, int k) {

    std::map<int, int> freq;

    for (int x : nums) {
        freq[x]++;
    }

    std::vector<std::pair<int, int>> v(
        freq.begin(), freq.end()
    );

    std::sort(v.begin(), v.end(),
        [](const std::pair<int, int>& a,
           const std::pair<int, int>& b) {
            if (a.second == b.second) {
                return a.first < b.first;
            }
            return a.second > b.second;
        });

    std::vector<int> result;

    for (int i = 0; i < k && i < v.size(); i++) {
        result.push_back(v[i].first);
    }

    return result;
}

int main() {
    std::vector<int> nums = {1, 1, 1, 2, 2, 3};

    auto result = topKFrequent(nums, 2);

    for (int x : result) {
        std::cout << x << " ";
    }

    return 0;
}
