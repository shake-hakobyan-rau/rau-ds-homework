#include <set>
#include <iostream>
#include <cassert>
#include <iterator>

int rangeCount(const std::set<int>& s, int low, int high) {
    if (low > high || s.empty()) {
        return 0;
    }
    auto it_low = s.lower_bound(low);
    auto it_high = s.upper_bound(high);
    return static_cast<int>(std::distance(it_low, it_high));
}

int main() {
    std::set<int> s = {1, 3, 5, 7, 9, 11, 13, 15};
    assert(rangeCount(s, 5, 11) == 4);
    assert(rangeCount(s, 4, 12) == 4);
    assert(rangeCount(s, 1, 15) == 8);
    assert(rangeCount(s, 20, 30) == 0);
    assert(rangeCount(s, 10, 5) == 0);
    assert(rangeCount({}, 1, 10) == 0);

    std::cout << "rangeCount passed!" << std::endl;
    return 0;
}
