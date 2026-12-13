#include <iostream>
#include <map>
#include <string>

int firstUniqueChar(const std::string& s){
std::map<char, int> counts;
for(char c : s){
counts[c]++;    
}
for(int i = 0; i < static_cast<int>(s.size()); i++){
    if(counts[s[i]] == 1){
        return i;
    }
}
return -1;
}
int main(){
std::string s = "leetcode";
std::cout << firstUniqueChar(s) << '\n';  // 0 ('l')

std::string s2 = "loveleetcode";
std::cout << firstUniqueChar(s2) << '\n';  // 2 ('v')
return 0;    
}
