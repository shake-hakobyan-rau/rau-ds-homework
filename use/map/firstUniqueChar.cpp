#include <iostream>
#include <string>
#include <map>

int firstUniqueChar(const std::string& s) {
    std::map<char, int> freq;

    for (char c : s) {
        freq[c]++;
    }

    for (int i = 0; i < s.size(); i++) {
        if (freq[s[i]] == 1) {
            return i;
        }
    }

    return -1;
}

int main() {
    std::cout << firstUniqueChar("leetcode") << '\n';
    std::cout << firstUniqueChar("loveleetcode") << '\n';

    return 0;
}
