#include <iostream>
#include <string>
#include <map>

bool isIsomorphic(const std::string& s, const std::string& t) {
    if (s.size() != t.size()) {
        return false;
    }

    std::map<char, char> map1;
    std::map<char, char> map2;

    for (int i = 0; i < s.size(); i++) {
        char a = s[i];
        char b = t[i];

        if (map1.count(a) && map1[a] != b) {
            return false;
        }

        if (map2.count(b) && map2[b] != a) {
            return false;
        }

        map1[a] = b;
        map2[b] = a;
    }

    return true;
}

int main() {
    std::cout << isIsomorphic("egg", "add") << '\n';
    std::cout << isIsomorphic("foo", "bar") << '\n';
    std::cout << isIsomorphic("paper", "title") << '\n';

    return 0;
}
