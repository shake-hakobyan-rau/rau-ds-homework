
#pragma once

#include <vector>
#include <list>
#include <functional>
#include <cstddef>
#include <stdexcept>

template <typename T, typename Hash = std::hash<T>>
class HashSet
{
private:
    using Element = T;
    using Bucket = std::list<Element>;

    std::vector<Bucket> table;
    Hash hasher;
    std::size_t num_buckets;

    std::size_t getBucketIndex(const T& element) const
    {
        return hasher(element) % num_buckets;
    }

public:
    explicit HashSet(std::size_t initial_buckets = 101)
        : table(initial_buckets),
          hasher(),
          num_buckets(initial_buckets)
    {
        if (initial_buckets == 0)
            throw std::invalid_argument("Invalid bucket count");
    }

    bool contains(const T& element) const
    {
        for (const auto& item : table[getBucketIndex(element)])
        {
            if (item == element)
                return true;
        }

        return false;
    }

    void insert(const T& element)
    {
        if (!contains(element))
            table[getBucketIndex(element)].push_back(element);
    }

    void remove(const T& element)
    {
        auto& bucket = table[getBucketIndex(element)];

        for (auto it = bucket.begin(); it != bucket.end(); ++it)
        {
            if (*it == element)
            {
                bucket.erase(it);
                return;
            }
        }
    }
};
