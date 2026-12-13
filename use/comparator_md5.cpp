#include <iostream>
#include <string>
#include <map>
#include <set>
#include <vector>

class Transaction {
public:
    std::string category;
    double amount;
    int timestamp;

    Transaction(std::string category, double amount, int timestamp)
        : category(category), amount(amount), timestamp(timestamp) {}

    bool operator<(const Transaction& other) const {
        if (category != other.category)
            return category < other.category;

        return timestamp < other.timestamp;
    }
};

class TransactionManager {
private:
    std::map<std::string, std::set<Transaction>> transactions;

public:
    // Добавление транзакции
    void addTransaction(const Transaction& t) {
        transactions[t.category].insert(t);
    }

    // Общая сумма по категории
    double getTotalByCategory(const std::string& category) {
        double total = 0.0;

        auto it = transactions.find(category);

        if (it == transactions.end())
            return 0.0;

        for (const auto& t : it->second) {
            total += t.amount;
        }

        return total;
    }

    // Сумма за определенный промежуток времени
    double getTotalByCategoryInTimeRange(
        const std::string& category, int start, int end) {

        double total = 0.0;

        auto it = transactions.find(category);

        if (it == transactions.end())
            return 0.0;

        for (const auto& t : it->second) {
            if (t.timestamp >= start && t.timestamp <= end) {
                total += t.amount;
            }
        }

        return total;
    }

    // Получение всех категорий
    std::vector<std::string> getAllCategories() {
        std::vector<std::string> result;

        for (const auto& pair : transactions) {
            result.push_back(pair.first);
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

    double foodTotal = manager.getTotalByCategory("Food");
    double foodInRange =
        manager.getTotalByCategoryInTimeRange("Food", 1000, 1002);

    std::cout << "Food total: " << foodTotal << std::endl;
    std::cout << "Food in range: " << foodInRange << std::endl;

    auto categories = manager.getAllCategories();

    for (const auto& category : categories) {
        std::cout << category << std::endl;
    }

    return 0;
}