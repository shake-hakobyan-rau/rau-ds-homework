#include <iostream>
#include <set>
#include <vector>

class TimeInterval{
public:
int start;
int end;
TimeInterval(int s, int e) : start(s), end(e){}
bool operator < (const TimeInterval& other) const{
    return end <= other.start;
}
};
std::vector<TimeInterval> getNonOverlapingIntervals
(const std::vector<TimeInterval>& intervals){
        std::set<TimeInterval> uniqueIntervals(intervals.begin(), intervals.end());
        return std::vector<TimeInterval>(uniqueIntervals.begin(), uniqueIntervals.end());    
   }         
        
int main(){
std::vector<TimeInterval> intervals = {
    TimeInterval(60, 120),
    TimeInterval(100, 180),
    TimeInterval(200, 240)
};

auto merged = getNonOverlapingIntervals(intervals);
// Ожидаемый результат: [(60,120), (200,240)]
for(const auto& interval : merged){
    std::cout << "[" << interval.start << ", " << interval.end << "] ";
}
std::cout << std::endl;
return 0;    
}
