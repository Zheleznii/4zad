#ifndef BANKACCOUNT_H
#define BANKACCOUNT_H

#include <vector>
#include <memory>
#include "User.h"
#include "Transaction.h"

class BankAccount {
private:
    std::vector<std::unique_ptr<User>> users;
    int nextUserId;
    
public:
    BankAccount();
    User* createUser();
    void executeTransaction(std::shared_ptr<Transaction> transaction);
    void printAllUsers() const;
    User* findUser(int id) const;
};

#endif