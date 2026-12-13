#include <iostream>
#include <set>
#include <iterator>

int findClosest(const std::set<int>& s, int target){
    if(s.empty()){
        return -1;
    }
    auto it = s.lower_bound(target);
    if(it == s.begin()){
        return *it;
    }
    if(it == s.end()){
        return *std::prev(it);
    }
    auto prev_it = std::prev(it);
    if(target - *prev_it <= *it - target){
        return *prev_it;
    } 
    return *it;
}
int main(){
std::set<int> s = {1, 5, 10, 15, 20};
std::cout << findClosest(s, 12) << std::endl;
std::cout << findClosest(s, 13) << std::endl;
std::cout << findClosest(s, 3) << std::endl;
return 0;
}
