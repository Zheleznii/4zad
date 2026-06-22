#include "User.h"
#include <iostream>

User::User(int userId) : id(userId) {}

int User::getId() const { return id; }

double User::getBalance() const {
    double balance = 0;
    for (const auto& transaction : history) {
        // Проверяем тип транзакции
        if (auto deposit = std::dynamic_pointer_cast<Deposit>(transaction)) {
            balance += deposit->getAmount();
        } else if (auto withdraw = std::dynamic_pointer_cast<Withdraw>(transaction)) {
            balance -= withdraw->getAmount();
        } else if (auto transfer = std::dynamic_pointer_cast<Transfer>(transaction)) {
            // Проверяем, входящий это перевод или исходящий
            std::string desc = transfer->getDescription();
            if (desc.find("Входящий") != std::string::npos) {
                balance += transfer->getAmount();
            } else if (desc.find("Исходящий") != std::string::npos) {
                balance -= transfer->getAmount();
            }
        }
    }
    return balance;
}

void User::addTransaction(std::shared_ptr<Transaction> transaction) {
    history.push_back(transaction);
}

void User::printHistory() const {
    std::cout << "\nИстория пользователя " << id << " (баланс: " << getBalance() << "):" << std::endl;
    for (const auto& trans : history) {
        std::cout << "  - " << trans->getDescription() << std::endl;
    }
}