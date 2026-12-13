#include <iostream>
#include <set>
#include <vector>

std::vector<int> findMissingNumbers(const std::vector<int>& nums, int N){
std::set<int> present_numbers(nums.begin(), nums.end());
std::vector<int> missing;
for(int i = 1; i <= N; i++){
if(present_numbers.find(i) == present_numbers.end()){
    missing.push_back(i);
}
}
return missing;
}
int main(){
std::vector<int> nums = {1, 3, 5, 6};
auto result = findMissingNumbers(nums, 6);
for(int num : result){
    std::cout << num << " ";
}
std::cout << '\n';
return 0;    
}
