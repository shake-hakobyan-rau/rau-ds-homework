#include <iostream>
#include <vector>
#include <set>
#include <iterator>

class TimeInterval {
public:
    int start;
    int end;

    TimeInterval(int start, int end)
        : start(start), end(end) {}

    bool operator<(const TimeInterval& other) const {
        if (start == other.start) {
            return end < other.end;
        }

        return start < other.start;
    }
};

std::vector<TimeInterval> getNonOverlapingIntervals(
    const std::vector<TimeInterval>& intervals) {

    std::set<TimeInterval> s;

    for (const auto& interval : intervals) {
        auto it = s.lower_bound(interval);

        if (it != s.end() && it->start < interval.end) {
            continue;
        }

        if (it != s.begin()) {
            auto prev = std::prev(it);

            if (prev->end > interval.start) {
                continue;
            }
        }

        s.insert(interval);
    }

    return std::vector<TimeInterval>(s.begin(), s.end());
}

int main() {
    std::vector<TimeInterval> intervals = {
        TimeInterval(60, 120),
        TimeInterval(100, 180),
        TimeInterval(200, 240)
    };

    auto result = getNonOverlapingIntervals(intervals);

    for (const auto& interval : result) {
        std::cout << "(" << interval.start << ", "
                  << interval.end << ")" << '\n';
    }

    return 0;
}
