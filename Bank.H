#pragma once
#include "Account.h"
#include <string>
#include <vector>

class Bank {
    std::string         bankName;
    std::string         dataFile;
    std::string         backupFile;
    std::vector<Account*> accounts;
    int                 nextAccountId;

    std::string  generateAccountNumber();
    Account*     findAccount(const std::string& accNum) const;

    bool fileExists(const std::string& path) const;
    void createBackup() const;
    bool saveToFile()   const;
    bool loadFromFile();

public:
    explicit Bank(const std::string& name,
                  const std::string& file   = "bank_data.txt",
                  const std::string& backup = "bank_data.bak");
    ~Bank();

    Account* createAccount(const std::string& type,
                           const std::string& name,
                           double initialDeposit,
                           const std::string& pin);

    void deleteAccount(const std::string& accNum, const std::string& pin);

    Account* login(const std::string& accNum, const std::string& pin);

    bool transfer(const std::string& fromAcc,
                  const std::string& toAcc,
                  double amount,
                  const std::string& pin);

    void printSummary() const;
    void listAllAccounts() const;
    void findByName(const std::string& name) const;

    std::string getName() const;
};