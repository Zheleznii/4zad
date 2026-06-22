#include "BankAccount.h"
#include <iostream>
#include <algorithm>

int main() {
    // Включаем поддержку UTF-8 для консоли Windows
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#else
// Для Linux / macOS обычно достаточно локали
    std::setlocale(LC_ALL, "ru_RU.UTF-8");
#endif

    BankAccount bank;

BankAccount::BankAccount() : nextUserId(1) {}

User* BankAccount::createUser() {
    users.push_back(std::make_unique<User>(nextUserId++));
    return users.back().get();
}

User* BankAccount::findUser(int id) const {
    auto it = std::find_if(users.begin(), users.end(),
        [id](const std::unique_ptr<User>& user) {
            return user->getId() == id;
        });
    return (it != users.end()) ? it->get() : nullptr;
}

void BankAccount::executeTransaction(std::shared_ptr<Transaction> transaction) {
    try {
        transaction->execute();
        std::cout << "✓ Транзакция выполнена: " << transaction->getDescription() << std::endl;
        if (transaction->calculateFee() > 0) {
            std::cout << "  Комиссия: " << transaction->calculateFee() << std::endl;
        }
    } catch (const std::exception& e) {
        std::cout << "✗ Ошибка: " << e.what() << std::endl;
    }
}

void BankAccount::printAllUsers() const {
    std::cout << "\n=== Все пользователи ===" << std::endl;
    for (const auto& user : users) {
        std::cout << "Пользователь " << user->getId() 
                  << " | Баланс: " << user->getBalance() << std::endl;
    }
    std::cout << "========================" << std::endl;
}
bank.printAllUsers();

return 0;
}
