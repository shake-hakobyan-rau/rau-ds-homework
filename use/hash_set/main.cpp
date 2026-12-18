
#include "HashSet.h"
#include <iostream>
#include <cassert>
#include <string>

int main()
{
    HashSet<int> numbers(5);

    assert(!numbers.contains(1));

    numbers.insert(1);
    numbers.insert(6);
    numbers.insert(11);
    numbers.insert(1);

    assert(numbers.contains(1));
    assert(numbers.contains(6));
    assert(numbers.contains(11));

    numbers.remove(1);

    assert(!numbers.contains(1));
    assert(numbers.contains(6));
    assert(numbers.contains(11));

    numbers.remove(100);

    HashSet<std::string> words;

    words.insert("hello");
    words.insert("world");

    assert(words.contains("hello"));
    assert(words.contains("world"));

    words.remove("hello");

    assert(!words.contains("hello"));
    assert(words.contains("world"));

    std::cout << "All tests passed.\n";

    return 0;
}
