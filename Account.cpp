#include "Account.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <cctype>

using std::string;
using std::cout;
using std::fixed;
using std::setprecision;
using std::setw;
using std::left;

// ─────────────────────────────────────────────
//  Upgrade 2: Validation helpers
// ─────────────────────────────────────────────
namespace Validate {
    bool pin(const string& p) {
        if (p.length() != 4) return false;
        for (char c : p)
            if (!std::isdigit(static_cast<unsigned char>(c))) return false;
        return true;
    }

    bool name(const string& n) {
        if (n.empty()) return false;
        for (char c : n)
            if (!std::isalpha(static_cast<unsigned char>(c)) && c != ' ') return false;
        return true;
    }

    bool amount(double a) { return a > 0.0; }

    bool accountNumber(const string& a) {
        return a.length() >= 6;
    }
}

// ─────────────────────────────────────────────
//  Account base
// ─────────────────────────────────────────────
Account::Account()
    : balance(0.0), failedAttempts(0), locked(false) {}

Account::Account(const string& accNum, const string& name,
                 double initialBalance, const string& p)
    : accountNumber(accNum), ownerName(name),
      balance(initialBalance), pin(p),
      failedAttempts(0), locked(false) {}

string Account::getAccountNumber() const { return accountNumber; }
string Account::getOwnerName()     const { return ownerName; }
double Account::getBalance()       const { return balance; }
string Account::getPin()           const { return pin; }
bool   Account::isLocked()         const { return locked; }
int    Account::getFailedAttempts()const { return failedAttempts; }
const std::vector<Transaction>& Account::getHistory() const { return history; }

// ── Upgrade 4C: PIN lockout ──
bool Account::verifyPin(const string& inputPin) {
    if (locked) {
        cout << "  [!] Account is locked after 3 failed attempts. Contact support.\n";
        return false;
    }
    if (pin == inputPin) {
        failedAttempts = 0;
        return true;
    }
    ++failedAttempts;
    int remaining = 3 - failedAttempts;
    if (failedAttempts >= 3) {
        locked = true;
        cout << "  [!] Account LOCKED — too many wrong PIN attempts.\n";
    } else {
        cout << "  [!] Incorrect PIN. " << remaining
             << " attempt(s) remaining.\n";
    }
    return false;
}

void Account::resetFailedAttempts() {
    failedAttempts = 0;
    locked = false;
}

void Account::setLockState(bool lk, int attempts) {
    locked = lk;
    failedAttempts = attempts;
}

// ── Deposit ──
bool Account::deposit(double amount, const string& desc) {
    if (!Validate::amount(amount)) {
        cout << "  [!] Deposit amount must be positive.\n";
        return false;
    }
    balance += amount;
    history.emplace_back("DEPOSIT", amount, balance, desc);
    cout << "  ✔  Deposited Rs." << fixed << setprecision(2) << amount
         << "  |  New balance: Rs." << balance << "\n";
    return true;
}

// ── Withdraw (base — no minimum balance) ──
bool Account::withdraw(double amount, const string& desc) {
    if (!Validate::amount(amount)) {
        cout << "  [!] Amount must be positive.\n";
        return false;
    }
    if (amount > balance) {
        cout << "  [!] Insufficient funds. Available: Rs."
             << fixed << setprecision(2) << balance << "\n";
        return false;
    }
    balance -= amount;
    history.emplace_back("WITHDRAWAL", amount, balance, desc);
    cout << "  ✔  Withdrawn Rs." << fixed << setprecision(2) << amount
         << "  |  Remaining: Rs." << balance << "\n";
    return true;
}

// ── Display balance ──
void Account::displayBalance() const {
    string masked = string(accountNumber.length() > 4
                           ? accountNumber.length() - 4 : 0, '*')
                  + accountNumber.substr(accountNumber.length() > 4
                                         ? accountNumber.length() - 4 : 0);
    cout << "\n  ┌─────────────────────────────────────┐\n";
    cout << "  │  Account   : " << masked << "\n";
    cout << "  │  Holder    : " << ownerName << "\n";
    cout << "  │  Type      : " << getAccountType() << "\n";
    cout << "  │  Balance   : Rs." << fixed << setprecision(2) << balance << "\n";
    cout << "  │  Interest  : " << getInterestRate() * 100 << "% p.a.\n";
    if (locked)
        cout << "  │  Status    : LOCKED\n";
    cout << "  └─────────────────────────────────────┘\n\n";
}

// ── Statement ──
void Account::printStatement(int lastN) const {
    cout << "\n  ── Transaction History (last " << lastN << ") ──\n";
    cout << "  " << string(72, '-') << "\n";
    cout << "  " << left << setw(12) << "Type"
         << setw(12) << "Amount"
         << setw(14) << "Balance After"
         << setw(22) << "Timestamp"
         << "Description\n";
    cout << "  " << string(72, '-') << "\n";
    int start = std::max(0, (int)history.size() - lastN);
    for (int i = start; i < (int)history.size(); ++i) {
        const auto& tx = history[i];
        cout << "  " << left << setw(12) << tx.type
             << setw(12) << fixed << setprecision(2) << tx.amount
             << setw(14) << tx.balanceAfter
             << setw(22) << tx.timestamp
             << tx.description << "\n";
    }
    if (history.empty()) cout << "  (No transactions yet)\n";
    cout << "  " << string(72, '-') << "\n\n";
}

// ── Upgrade 4A: Filtered statement ──
void Account::printFiltered(const string& typeFilter) const {
    cout << "\n  ── Filtered: " << typeFilter << " ──\n";
    cout << "  " << string(72, '-') << "\n";
    cout << "  " << left << setw(12) << "Type"
         << setw(12) << "Amount"
         << setw(14) << "Balance After"
         << setw(22) << "Timestamp"
         << "Description\n";
    cout << "  " << string(72, '-') << "\n";
    bool any = false;
    for (const auto& tx : history) {
        if (tx.type == typeFilter) {
            cout << "  " << left << setw(12) << tx.type
                 << setw(12) << fixed << setprecision(2) << tx.amount
                 << setw(14) << tx.balanceAfter
                 << setw(22) << tx.timestamp
                 << tx.description << "\n";
            any = true;
        }
    }
    if (!any) cout << "  (No " << typeFilter << " transactions found)\n";
    cout << "  " << string(72, '-') << "\n\n";
}

// ── Serialization ──
string Account::serialize() const {
    std::ostringstream oss;
    oss << getAccountType() << "," << accountNumber << ","
        << ownerName << "," << fixed << setprecision(2) << balance
        << "," << pin << "," << (locked ? 1 : 0) << "," << failedAttempts << "\n";
    for (const auto& tx : history)
        oss << "TX:" << tx.serialize() << "\n";
    oss << "END\n";
    return oss.str();
}

void Account::loadHistory(const std::vector<Transaction>& txs) {
    history = txs;
}

// ─────────────────────────────────────────────
//  SavingsAccount
// ─────────────────────────────────────────────
SavingsAccount::SavingsAccount(const string& accNum, const string& name,
                               double initialBalance, const string& p)
    : Account(accNum, name, initialBalance, p) {}

string SavingsAccount::getAccountType()  const { return "Savings"; }
double SavingsAccount::getInterestRate() const { return INTEREST_RATE; }

bool SavingsAccount::withdraw(double amount, const string& desc) {
    if (!Validate::amount(amount)) {
        cout << "  [!] Amount must be positive.\n";
        return false;
    }
    if (balance - amount < MIN_BALANCE) {
        cout << "  [!] Savings accounts must maintain a minimum balance of Rs."
             << MIN_BALANCE << "\n";
        return false;
    }
    balance -= amount;
    history.emplace_back("WITHDRAWAL", amount, balance, desc);
    cout << "  ✔  Withdrawn Rs." << fixed << setprecision(2) << amount
         << "  |  Remaining: Rs." << balance << "\n";
    return true;
}

void SavingsAccount::applyMonthlyInterest() {
    double interest = balance * INTEREST_RATE / 12.0;
    deposit(interest, "Monthly Interest Credit");
}

// ─────────────────────────────────────────────
//  CurrentAccount
// ─────────────────────────────────────────────
CurrentAccount::CurrentAccount(const string& accNum, const string& name,
                               double initialBalance, const string& p)
    : Account(accNum, name, initialBalance, p) {}

string CurrentAccount::getAccountType()  const { return "Current"; }
double CurrentAccount::getInterestRate() const { return INTEREST_RATE; }

bool CurrentAccount::withdraw(double amount, const string& desc) {
    if (!Validate::amount(amount)) {
        cout << "  [!] Amount must be positive.\n";
        return false;
    }
    if (balance - amount < -OVERDRAFT_LIMIT) {
        cout << "  [!] Overdraft limit (Rs." << OVERDRAFT_LIMIT << ") exceeded.\n";
        return false;
    }
    balance -= amount;
    history.emplace_back("WITHDRAWAL", amount, balance, desc);
    cout << "  ✔  Withdrawn Rs." << fixed << setprecision(2) << amount
         << "  |  Remaining: Rs." << balance << "\n";
    return true;
}