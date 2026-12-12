#include <iostream>
#include <set>
#include <vector>
#include <algorithm>
#include <iterator>

std::vector<int> symmetricDifference(const std::vector<int>& v1,
                                    const std::vector<int>& v2){
std::set<int> set1(v1.begin(), v1.end());
std::set<int> set2(v2.begin(), v2.end());
std::vector<int> result;
std::set_symmetric_difference(
    set1.begin(), set1.end(),
    set2.begin(), set2.end(),
    std::back_inserter(result)
);
return result;                                        
}
int main(){
std::vector<int> arr1 = {1, 2, 3, 4};
std::vector<int> arr2 = {3, 4, 5, 6};
auto result = symmetricDifference(arr1, arr2);
for(int x : result){
std::cout << x << " ";
}  
std::cout << '\n';
return 0;    
}
