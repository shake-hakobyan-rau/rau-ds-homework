#include <iostream>
#include <iterator>
#include <set>
#include <algorithm>

int rangeCount(const std::set<int>& s, int low, int high){
    auto it_low = s.lower_bound(low);
    auto it_high = s.upper_bound(high);
    return std::distance(it_low, it_high);
}  
int main(){
std::set<int> s = {1, 3, 5, 7, 9, 11, 13, 15};
std::cout << rangeCount(s, 5, 11) << '\n';
return 0;    
}
