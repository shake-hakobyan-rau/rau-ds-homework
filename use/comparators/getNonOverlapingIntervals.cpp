#include <iostream>
#include <vector>
#include <set>
#include <cassert>

class TimeInterval {
public:
    int start;
    int end;
    TimeInterval(int start, int end) {
        this->start = start;
        this->end = end;
    }
    bool operator<(const TimeInterval& other) const {
        if (start != other.start) {
            return start < other.start;
        }
        return end < other.end;
    }
};

std::vector<TimeInterval> getNonOverlapingIntervals(
    const std::vector<TimeInterval>& intervals) {
    std::set<TimeInterval> s;
    for (int i = 0; i < intervals.size(); i++) {
        bool overlap = false;
        for (auto it = s.begin(); it != s.end(); it++) {
            if (intervals[i].start < it->end &&
                it->start < intervals[i].end) {
                overlap = true;
                break;
            }
        }
        if (!overlap) {
            s.insert(intervals[i]);
        }
    }
    return std::vector<TimeInterval>(s.begin(), s.end());
}

void test() {
    std::vector<TimeInterval> intervals = {
        TimeInterval(60, 120),
        TimeInterval(100, 180),
        TimeInterval(200, 240)
    };

    auto result = getNonOverlapingIntervals(intervals);

    assert(result.size() == 2);
    assert(result[0].start == 60);
    assert(result[0].end == 120);
    assert(result[1].start == 200);
    assert(result[1].end == 240);

    assert(getNonOverlapingIntervals({}).empty());
}

int main() {
    test();
    return 0;
}