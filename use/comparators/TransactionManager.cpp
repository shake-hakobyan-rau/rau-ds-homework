#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>

class Transaction {
public:
    std::string category;
    double amount;
    int timestamp;

    Transaction(const std::string& category,
                double amount, int timestamp)
        : category(category),
          amount(amount),
          timestamp(timestamp) {}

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

    double getTotalByCategory(
        const std::string& category) const {

        auto it = transactions.find(category);

        if (it == transactions.end()) {
            return 0.0;
        }

        double total = 0;

        for (const auto& t : it->second) {
            total += t.amount;
        }

        return total;
    }

    double getTotalByCategoryInTimeRange(
        const std::string& category,
        int start, int end) const {

        auto it = transactions.find(category);

        if (it == transactions.end() || start > end) {
            return 0.0;
        }

        const auto& s = it->second;

        auto first = s.lower_bound(
            Transaction(category, 0, start)
        );

        auto last = s.upper_bound(
            Transaction(category, 0, end)
        );

        double total = 0;

        for (auto i = first; i != last; ++i) {
            total += i->amount;
        }

        return total;
    }

    std::vector<std::string> getAllCategories() const {
        std::vector<std::string> result;

        for (const auto& p : transactions) {
            result.push_back(p.first);
        }

        return result;
    }
};

int main() {
    TransactionManager manager;

    manager.addTransaction(Transaction("Food", 50.0, 1000));
    manager.addTransaction(Transaction("Transport", 20.0, 1001));
    manager.addTransaction(Transaction("Food", 30.0, 1002));
    manager.addTransaction(Transaction("Food", 25.0, 1500));

    std::cout << manager.getTotalByCategory("Food") << '\n';

    std::cout << manager.getTotalByCategoryInTimeRange(
        "Food", 1000, 1002
    ) << '\n';

    for (const auto& category : manager.getAllCategories()) {
        std::cout << category << '\n';
    }

    return 0;
}
