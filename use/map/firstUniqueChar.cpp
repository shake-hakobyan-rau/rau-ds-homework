#include <iostream>
#include <map>
#include <string>
#include <cassert>

int firstUniqueChar(const std::string& s) {
    std::map<char, int> m;
    for (int i = 0; i < s.size(); i++) {
        m[s[i]]++;
    }
    for (int i = 0; i < s.size(); i++) {
        if (m[s[i]] == 1) {
            return i;
        }
    }
    return -1;
}

void test() {
    assert(firstUniqueChar("leetcode") == 0);
    assert(firstUniqueChar("loveleetcode") == 2);
    assert(firstUniqueChar("aabb") == -1);
    assert(firstUniqueChar("a") == 0);
    assert(firstUniqueChar("") == -1);
}

int main() {
    test();
    return 0;
}