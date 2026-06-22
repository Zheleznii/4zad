#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
#include <memory>

// Forward declaration
class User;

class Transaction {
public:
    virtual ~Transaction() = default;
    virtual void execute() = 0;
    virtual double calculateFee() const = 0;
    virtual std::string getDescription() const = 0;
    virtual double getAmount() const = 0;
};

class Deposit : public Transaction {
private:
    double amount;
    User* user;
    
public:
    Deposit(User* u, double amt);
    void execute() override;
    double calculateFee() const override;
    std::string getDescription() const override;
    double getAmount() const override;
};

class Withdraw : public Transaction {
private:
    double amount;
    User* user;
    
public:
    Withdraw(User* u, double amt);
    void execute() override;
    double calculateFee() const override;
    std::string getDescription() const override;
    double getAmount() const override;
};

class Transfer : public Transaction {
private:
    double amount;
    User* fromUser;
    User* toUser;
    bool isIncoming; // Для различения входящих и исходящих переводов
    
public:
    Transfer(User* from, User* to, double amt, bool incoming = false);
    void execute() override;
    double calculateFee() const override;
    std::string getDescription() const override;
    double getAmount() const override;
};

#endif