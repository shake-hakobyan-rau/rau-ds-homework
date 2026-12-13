#include <iostream>
#include <string>
#include <map>

bool isIsomorphic(const std::string& s,
                  const std::string& t) {
    if (s.size() != t.size()) {
        return false;
    }

    std::map<char, char> a;
    std::map<char, char> b;

    for (int i = 0; i < s.size(); i++) {
        if (a.count(s[i]) && a[s[i]] != t[i]) {
            return false;
        }

        if (b.count(t[i]) && b[t[i]] != s[i]) {
            return false;
        }

        a[s[i]] = t[i];
        b[t[i]] = s[i];
    }

    return true;
}

int main() {
    std::cout << isIsomorphic("egg", "add") << '\n';
    std::cout << isIsomorphic("foo", "bar") << '\n';
    std::cout << isIsomorphic("paper", "title") << '\n';

    return 0;
}
