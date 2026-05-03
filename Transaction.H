#pragma once
#include <string>

class Transaction {
public:
    std::string type;        // DEPOSIT / WITHDRAWAL / TRANSFER
    double      amount;
    double      balanceAfter;
    std::string timestamp;
    std::string description;

    Transaction();
    Transaction(const std::string& type, double amount,
                double balanceAfter, const std::string& description = "");

    std::string serialize()   const;
    static Transaction deserialize(const std::string& line);
};