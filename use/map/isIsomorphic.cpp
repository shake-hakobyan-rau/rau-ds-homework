#include <iostream>
#include <map>
#include <string>
#include <cassert>

bool isIsomorphic(const std::string& s, const std::string& t) {
    if (s.size() != t.size()) {
        return false;
    }
    std::map<char, char> m1;
    std::map<char, char> m2;
    for (int i = 0; i < s.size(); i++) {
        if (m1.count(s[i]) && m1[s[i]] != t[i]) {
            return false;
        }
        if (m2.count(t[i]) && m2[t[i]] != s[i]) {
            return false;
        }
        m1[s[i]] = t[i];
        m2[t[i]] = s[i];
    }
    return true;
}

void test() {
    assert(isIsomorphic("egg", "add") == true);
    assert(isIsomorphic("foo", "bar") == false);
    assert(isIsomorphic("paper", "title") == true);
    assert(isIsomorphic("ab", "aa") == false);
    assert(isIsomorphic("abc", "ab") == false);
    assert(isIsomorphic("", "") == true);
}

int main() {
    test();
    return 0;
}