#include <iostream>
#include <set>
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
        return *s.rbegin();
    }

    auto left = std::prev(it);

    if (1LL * target - *left <= 1LL * *it - target) {
        return *left;
    }

    return *it;
}

int main() {
    std::set<int> s = {1, 5, 10, 15, 20};

    std::cout << findClosest(s, 12) << '\n';
    std::cout << findClosest(s, 13) << '\n';

    return 0;
}
