#include <iostream>
#include <vector>
#include <map>
#include <algorithm>

std::vector<int> topKFrequent(const std::vector<int>& nums, int k) {
    std::map<int, int> freq;

    // Считаем частоту каждого числа
    for (int num : nums) {
        freq[num]++;
    }

    // Создаём вектор пар: число и его частота
    std::vector<std::pair<int, int>> arr;

    for (auto p : freq) {
        arr.push_back(p);
    }

    // Сортируем по частоте в порядке убывания
    std::sort(arr.begin(), arr.end(),
        [](const auto& a, const auto& b) {
            return a.second > b.second;
        });

    // Берём k самых частых элементов
    std::vector<int> result;

    for (int i = 0; i < k && i < arr.size(); i++) {
        result.push_back(arr[i].first);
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
