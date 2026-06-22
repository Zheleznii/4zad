#include <iostream>
#include <memory>
#include "BankAccount.h"
#include "User.h"
#include "Transaction.h"

int main() {
    BankAccount bank;
    
    std::cout << "===================================" << std::endl;
    std::cout << "  БАНКОВСКАЯ СИСТЕМА ТРАНЗАКЦИЙ" << std::endl;
    std::cout << "===================================\n" << std::endl;
    
    // Создаем пользователей
    User* user1 = bank.createUser();
    User* user2 = bank.createUser();
    User* user3 = bank.createUser();
    
    std::cout << "Созданы пользователи с ID: " 
              << user1->getId() << ", " 
              << user2->getId() << ", " 
              << user3->getId() << "\n" << std::endl;
    
    // Депозиты
    std::cout << "--- Депозиты ---" << std::endl;
    bank.executeTransaction(std::make_shared<Deposit>(user1, 1000));
    bank.executeTransaction(std::make_shared<Deposit>(user2, 500));
    bank.executeTransaction(std::make_shared<Deposit>(user3, 200));
    
    // Выводы
    std::cout << "\n--- Выводы ---" << std::endl;
    bank.executeTransaction(std::make_shared<Withdraw>(user1, 100));
    bank.executeTransaction(std::make_shared<Withdraw>(user2, 50));
    
    // Переводы
    std::cout << "\n--- Переводы ---" << std::endl;
    bank.executeTransaction(std::make_shared<Transfer>(user1, user2, 200));
    bank.executeTransaction(std::make_shared<Transfer>(user2, user3, 50));
    
    // Попытка перевода с недостаточным балансом
    std::cout << "\n--- Попытка перевода с недостаточным балансом ---" << std::endl;
    bank.executeTransaction(std::make_shared<Transfer>(user1, user3, 1000));
    
    // Дополнительный перевод
    std::cout << "\n--- Дополнительный перевод ---" << std::endl;
    bank.executeTransaction(std::make_shared<Transfer>(user3, user1, 30));
    
    // Отображение информации
    bank.printAllUsers();
    
    // История пользователей
    user1->printHistory();
    user2->printHistory();
    user3->printHistory();
    
    std::cout << "\n===================================" << std::endl;
    std::cout << "  Работа программы завершена" << std::endl;
    std::cout << "===================================" << std::endl;
    
    return 0;
}