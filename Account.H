#pragma once
#include "Transaction.h"
#include <string>
#include <vector>

// ─────────────────────────────────────────────
//  Validation helpers (Upgrade 2)
// ─────────────────────────────────────────────
namespace Validate {
    bool pin(const std::string& p);          // exactly 4 digits
    bool name(const std::string& n);         // non-empty, letters/spaces only
    bool amount(double a);                   // strictly positive
    bool accountNumber(const std::string& a);
}

// ─────────────────────────────────────────────
//  Abstract base class
// ─────────────────────────────────────────────
class Account {
protected:
    std::string accountNumber;
    std::string ownerName;
    double      balance;
    std::string pin;
    int         failedAttempts;              // Upgrade 4C: lockout counter
    bool        locked;

    std::vector<Transaction> history;

public:
    Account();
    Account(const std::string& accNum, const std::string& name,
            double initialBalance, const std::string& pin);
    virtual ~Account() = default;

    // ── Getters ──
    std::string getAccountNumber() const;
    std::string getOwnerName()     const;
    double      getBalance()       const;
    std::string getPin()           const;
    bool        isLocked()         const;
    int         getFailedAttempts()const;
    const std::vector<Transaction>& getHistory() const;

    // ── Auth (Upgrade 4C: login-attempt limit) ──
    bool verifyPin(const std::string& inputPin);
    void resetFailedAttempts();

    // ── Core operations ──
    bool deposit(double amount, const std::string& desc = "Cash Deposit");
    virtual bool withdraw(double amount, const std::string& desc = "Cash Withdrawal");

    // ── Display ──
    void displayBalance() const;
    void printStatement(int lastN = 10) const;

    // ── Upgrade 4A: filtered statement ──
    void printFiltered(const std::string& typeFilter) const;

    // ── Abstract interface ──
    virtual std::string getAccountType()  const = 0;
    virtual double      getInterestRate() const = 0;

    // ── Serialization ──
    virtual std::string serialize() const;
    void loadHistory(const std::vector<Transaction>& txs);
    void setLockState(bool lk, int attempts);
};

// ─────────────────────────────────────────────
//  SavingsAccount
// ─────────────────────────────────────────────
class SavingsAccount : public Account {
    static constexpr double INTEREST_RATE = 0.04;
    static constexpr double MIN_BALANCE   = 500.0;
public:
    SavingsAccount() = default;
    SavingsAccount(const std::string& accNum, const std::string& name,
                   double initialBalance, const std::string& pin);

    std::string getAccountType()  const override;
    double      getInterestRate() const override;
    bool        withdraw(double amount,
                         const std::string& desc = "Cash Withdrawal") override;
    void        applyMonthlyInterest();
};

// ─────────────────────────────────────────────
//  CurrentAccount
// ─────────────────────────────────────────────
class CurrentAccount : public Account {
    static constexpr double INTEREST_RATE   = 0.0;
    static constexpr double OVERDRAFT_LIMIT = 10000.0;
public:
    CurrentAccount() = default;
    CurrentAccount(const std::string& accNum, const std::string& name,
                   double initialBalance, const std::string& pin);

    std::string getAccountType()  const override;
    double      getInterestRate() const override;
    bool        withdraw(double amount,
                         const std::string& desc = "Cash Withdrawal") override;
};