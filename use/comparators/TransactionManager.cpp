#include <iostream>
#include <map>
#include <set>
#include <vector>
#include <string>
#include <cassert>

class Transaction {
public:
    std::string category;
    double amount;
    int timestamp;
    Transaction(std::string category, double amount, int timestamp) {
        this->category = category;
        this->amount = amount;
        this->timestamp = timestamp;
    }
    bool operator<(const Transaction& other) const {
        if (category != other.category) {
            return category < other.category;
        }
        return timestamp < other.timestamp;
    }
};

class TransactionManager {
private:
    std::map<std::string, std::set<Transaction>> transactions;

public:
    void addTransaction(const Transaction& t) {
        transactions[t.category].insert(t);
    }

    double getTotalByCategory(const std::string& category) {
        auto it = transactions.find(category);
        if (it == transactions.end()) {
            return 0.0;
        }
        double sum = 0;
        for (auto t = it->second.begin(); t != it->second.end(); t++) {
            sum += t->amount;
        }
        return sum;
    }

    double getTotalByCategoryInTimeRange(
        const std::string& category, int start, int end) {
        auto it = transactions.find(category);
        if (it == transactions.end() || start > end) {
            return 0.0;
        }
        double sum = 0;
        auto t = it->second.lower_bound(
            Transaction(category, 0, start));
        while (t != it->second.end() && t->timestamp <= end) {
            sum += t->amount;
            t++;
        }
        return sum;
    }

    std::vector<std::string> getAllCategories() {
        std::vector<std::string> result;
        for (auto it = transactions.begin();
             it != transactions.end(); it++) {
            result.push_back(it->first);
        }
        return result;
    }
};

void test() {
    TransactionManager manager;

    manager.addTransaction(Transaction("Food", 50, 1000));
    manager.addTransaction(Transaction("Transport", 20, 1001));
    manager.addTransaction(Transaction("Food", 30, 1002));
    manager.addTransaction(Transaction("Food", 25, 1500));

    assert(manager.getTotalByCategory("Food") == 105);
    assert(manager.getTotalByCategory("Transport") == 20);
    assert(manager.getTotalByCategory("Other") == 0);

    assert(manager.getTotalByCategoryInTimeRange("Food", 1000, 1002) == 80);

    assert(manager.getTotalByCategoryInTimeRange("Food", 1500, 1500) == 25);

    assert((manager.getAllCategories() == std::vector<std::string>{"Food", "Transport"}));
}

int main() {
    test();
    return 0;
}