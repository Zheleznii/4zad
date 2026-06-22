#include "Transaction.h"
#include "User.h"
#include <stdexcept>
#include <iostream>

int main() {
    // Включаем поддержку UTF-8 для консоли Windows
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#else
// Для Linux / macOS обычно достаточно локали
    std::setlocale(LC_ALL, "ru_RU.UTF-8");
#endif

    Deposit bank;

// Deposit
Deposit::Deposit(User* u, double amt) : user(u), amount(amt) {}

void Deposit::execute() {
    if (amount <= 0) throw std::runtime_error("Сумма депозита должна быть положительной");
    user->addTransaction(std::make_shared<Deposit>(*this));
}

double Deposit::calculateFee() const { return 0; }

std::string Deposit::getDescription() const {
    return "Депозит +" + std::to_string(amount);
}

double Deposit::getAmount() const { return amount; }

// Withdraw
Withdraw::Withdraw(User* u, double amt) : user(u), amount(amt) {}

void Withdraw::execute() {
    if (amount <= 0) throw std::runtime_error("Сумма вывода должна быть положительной");
    if (user->getBalance() < amount) throw std::runtime_error("Недостаточно средств");
    user->addTransaction(std::make_shared<Withdraw>(*this));
}

double Withdraw::calculateFee() const { return 0; }

std::string Withdraw::getDescription() const {
    return "Вывод -" + std::to_string(amount);
}

double Withdraw::getAmount() const { return amount; }

// Transfer
Transfer::Transfer(User* from, User* to, double amt, bool incoming) 
    : fromUser(from), toUser(to), amount(amt), isIncoming(incoming) {}

void Transfer::execute() {
    if (amount <= 0) throw std::runtime_error("Сумма перевода должна быть положительной");
    
    if (!isIncoming) {
        // Исходящий перевод - проверяем баланс с учетом комиссии
        double fee = calculateFee();
        double totalAmount = amount + fee;
        
        if (fromUser->getBalance() < totalAmount) {
            throw std::runtime_error("Недостаточно средств для перевода с учетом комиссии");
        }
        
        // Записываем транзакцию для отправителя
        fromUser->addTransaction(std::make_shared<Transfer>(*this));
        
        // Создаем входящую транзакцию для получателя
        auto incomingTransfer = std::make_shared<Transfer>(fromUser, toUser, amount, true);
        toUser->addTransaction(incomingTransfer);
    } else {
        // Входящий перевод - просто добавляем в историю
        // (баланс будет рассчитываться при getBalance)
    }
}

double Transfer::calculateFee() const {
    if (isIncoming) return 0;
    // Комиссия: 1% от суммы, но не менее 1 и не более 50
    double fee = amount * 0.01;
    if (fee < 1) fee = 1;
    if (fee > 50) fee = 50;
    return fee;
}

std::string Transfer::getDescription() const {
    if (isIncoming) {
        return "Входящий перевод +" + std::to_string(amount) + " от пользователя " + 
               std::to_string(fromUser->getId());
    } else {
        return "Исходящий перевод -" + std::to_string(amount) + " пользователю " + 
               std::to_string(toUser->getId()) + " (комиссия: " + std::to_string(calculateFee()) + ")";
    }
}

double Transfer::getAmount() const { return amount; }
bank.printAllUsers();

return 0;