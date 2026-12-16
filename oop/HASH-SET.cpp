#include <iostream>
#include <vector>
#include <list>
#include <functional>
#include <cstddef>

template <typename T, typename Hash = std::hash<T>>
class HashSet {
private:
	using Element = T;
	using Bucket = std::list<Element>;
	std::vector<Bucket> table;
	Hash hasher;
	size_t num_buckets;

	size_t getBucketIndex(const T& element) const {
		return hasher(element) % num_buckets;
	}

public:
	explicit HashSet(size_t initial_buckets = 101) : table(initial_buckets), num_buckets(initial_buckets) {}

	bool contains(const T& element) const {
		size_t index = getBucketIndex(element);
		const Bucket& bucket = table[index];
		for(const T& item : bucket) {
			if(item == element) return true;
		}
		return false;
	}

	void insert(const T& element) {
		if(contains(element)) return;
		size_t index = getBucketIndex(element);
		table[index].push_back(element);
	}

	void remove(const T& element) {
		size_t index = getBucketIndex(element);
		Bucket& bucket = table[index];
		for(auto it = bucket.begin(); it != bucket.end(); ++it) {
			if(*it == element) {
				bucket.erase(it);
				return;
			}
		}
	}
};
int main()
{
HashSet<int> set(10);
for(int i = 1; i <= 5; ++i){
    set.insert(i);
}

std::cout << (set.contains(3) ? "Yes" : "NO") << std::endl;
std::cout << (set.contains(6) ? "Yes" : "NO") << std::endl;

set.insert(3);
std::cout << (set.contains(3) ? "Yes" : "NO") << std::endl;

set.remove(3);
std::cout << (set.contains(3) ? "Yes" : "NO") << std::endl;

set.remove(100);
std::cout << "(non-existing) successful" << std::endl;

	return 0;
}
