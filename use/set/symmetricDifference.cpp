#include <iostream>
#include <vector>
#include <set>

std::vector<int> symmetricDifference(
    const std::vector<int>& arr1,
    const std::vector<int>& arr2) {

    std::set<int> a(arr1.begin(), arr1.end());
    std::set<int> b(arr2.begin(), arr2.end());
    std::set<int> result;

    for (int x : a) {
        if (b.count(x) == 0) {
            result.insert(x);
        }
    }

    for (int x : b) {
        if (a.count(x) == 0) {
            result.insert(x);
        }
    }

    return std::vector<int>(result.begin(), result.end());
}

int main() {
    std::vector<int> arr1 = {1, 2, 3, 4};
    std::vector<int> arr2 = {3, 4, 5, 6};

    auto result = symmetricDifference(arr1, arr2);

    for (int x : result) {
        std::cout << x << " ";
    }

    return 0;
}
