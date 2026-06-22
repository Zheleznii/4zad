#ifndef USER_H
#define USER_H

#include <vector>
#include <memory>
#include <string>
#include "Transaction.h"

class User {
private:
    int id;
    std::vector<std::shared_ptr<Transaction>> history;
    
public:
    User(int userId);
    int getId() const;
    double getBalance() const;
    void addTransaction(std::shared_ptr<Transaction> transaction);
    void printHistory() const;
};

#endif