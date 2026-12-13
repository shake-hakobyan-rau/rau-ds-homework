#include <iostream>
#include <map>
#include <vector>
#include <string>
#include <algorithm>
#include <cassert>

std::vector<std::vector<std::string>> groupAnagrams(
    const std::vector<std::string>& words) {
    std::map<std::string, std::vector<std::string>> m;
    for (int i = 0; i < words.size(); i++) {
        std::string key = words[i];
        std::sort(key.begin(), key.end());
        m[key].push_back(words[i]);
    }
    std::vector<std::vector<std::string>> result;
    for (auto it = m.begin(); it != m.end(); it++) {
        result.push_back(it->second);
    }
    return result;
}

void test() {
    std::vector<std::string> words = {
        "eat", "tea", "tan", "ate", "nat", "bat"
    };

    std::vector<std::vector<std::string>> expected = {
        {"bat"},
        {"eat", "tea", "ate"},
        {"tan", "nat"}
    };

    assert(groupAnagrams(words) == expected);
    assert(groupAnagrams({}).empty());
    assert((groupAnagrams({"a"}) == std::vector<std::vector<std::string>>{{"a"}}));
}

int main() {
    test();
    return 0;
}