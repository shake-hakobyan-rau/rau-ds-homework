#include <vector>
#include <list>
#include <functional>
#include <iostream>
#include <cassert>
#include <string>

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
    explicit HashSet(size_t initial_buckets = 101)
        : table(initial_buckets > 0 ? initial_buckets : 1),
          num_buckets(initial_buckets > 0 ? initial_buckets : 1) {}

    bool contains(const T& element) const {
        size_t index = getBucketIndex(element);
        for (const auto& item : table[index]) {
            if (item == element) {
                return true;
            }
        }
        return false;
    }

    void insert(const T& element) {
        if (contains(element)) {
            return;
        }
        size_t index = getBucketIndex(element);
        table[index].push_back(element);
    }

    void remove(const T& element) {
        size_t index = getBucketIndex(element);
        table[index].remove(element);
    }
};

// Тест 1: Базовые операции (вставка, поиск, дубликаты, повторная вставка)
void test_basic_operations() {
    HashSet<int> set;
    assert(!set.contains(10));
    set.remove(10); // удаление из пустого множества

    set.insert(10);
    set.insert(20);
    set.insert(10); // дубликат
    assert(set.contains(10));
    assert(set.contains(20));
    assert(!set.contains(30));

    set.remove(10);
    assert(!set.contains(10));
    assert(set.contains(20));

    // Повторное добавление после удаления
    set.insert(10);
    assert(set.contains(10));
}

// Тест 2: Граничные значения (0, отрицательные числа, размер корзины 0 и 1)
void test_edge_cases() {
    // Защита от деления на 0 при размере 0
    HashSet<int> zero_buckets_set(0);
    zero_buckets_set.insert(42);
    assert(zero_buckets_set.contains(42));
    zero_buckets_set.remove(42);
    assert(!zero_buckets_set.contains(42));

    // Отрицательные числа и ноль
    HashSet<int> neg_set(5);
    neg_set.insert(0);
    neg_set.insert(-1);
    neg_set.insert(-100);
    assert(neg_set.contains(0));
    assert(neg_set.contains(-1));
    assert(neg_set.contains(-100));
    assert(!neg_set.contains(1));

    neg_set.remove(-1);
    assert(!neg_set.contains(-1));
    assert(neg_set.contains(-100));
}

// Тест 3: Коллизии и удаление из начала, середины и конца цепочки
void test_collisions() {
    // 1 корзина — все элементы гарантированно попадут в один список
    HashSet<std::string> one_bucket_set(1);
    one_bucket_set.insert("first");
    one_bucket_set.insert("second");
    one_bucket_set.insert("third");

    // Удаляем из середины
    one_bucket_set.remove("second");
    assert(!one_bucket_set.contains("second"));
    assert(one_bucket_set.contains("first"));
    assert(one_bucket_set.contains("third"));

    // Удаляем из начала
    one_bucket_set.remove("first");
    assert(!one_bucket_set.contains("first"));
    assert(one_bucket_set.contains("third"));

    // Удаляем последний оставшийся элемент
    one_bucket_set.remove("third");
    assert(!one_bucket_set.contains("third"));
}

// Тест 4: Кастомная хеш-функция
struct BadHasher {
    size_t operator()(int) const {
        return 0; // специально возвращаем 0 для всех чисел
    }
};

void test_custom_hasher() {
    HashSet<int, BadHasher> custom_set(10);
    custom_set.insert(5);
    custom_set.insert(15);
    custom_set.insert(25);

    assert(custom_set.contains(5));
    assert(custom_set.contains(15));
    assert(custom_set.contains(25));

    custom_set.remove(15);
    assert(!custom_set.contains(15));
    assert(custom_set.contains(5));
    assert(custom_set.contains(25));
}

// Тест 5: Много элементов (нагрузочный тест)
void test_many_elements() {
    HashSet<int> large_set(17);
    for (int i = -200; i <= 200; ++i) {
        large_set.insert(i);
    }


for (int i = -200; i <= 200; ++i) {
        assert(large_set.contains(i));
    }
    // Удаляем все четные числа
    for (int i = -200; i <= 200; i += 2) {
        large_set.remove(i);
    }
    for (int i = -200; i <= 200; ++i) {
        if (i % 2 == 0) {
            assert(!large_set.contains(i));
        } else {
            assert(large_set.contains(i));
        }
    }
}

int main() {
    test_basic_operations();
    test_edge_cases();
    test_collisions();
    test_custom_hasher();
    test_many_elements();

    std::cout << "All 5 HashSet test suites passed!" << std::endl;
    return 0;
}
