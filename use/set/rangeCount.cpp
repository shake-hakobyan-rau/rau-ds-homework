#include <iostream>
#include <set>
#include <iterator>

int rangeCount(const std::set<int>& s, int low, int high) {
    if (low > high) {
        return 0;
    }

    auto first = s.lower_bound(low);
    auto last = s.upper_bound(high);

    return std::distance(first, last);
}

int main() {
    std::set<int> s = {1, 3, 5, 7, 9, 11, 13, 15};

    std::cout << rangeCount(s, 5, 11) << '\n';

    return 0;
}
