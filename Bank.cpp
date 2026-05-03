#include "Bank.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>

using std::string;
using std::cout;
using std::cerr;
using std::fixed;
using std::setprecision;
using std::setw;
using std::left;

// ─────────────────────────────────────────────
//  Constructor / Destructor
// ─────────────────────────────────────────────
Bank::Bank(const string& name, const string& file, const string& backup)
    : bankName(name), dataFile(file), backupFile(backup), nextAccountId(1000001) {
    if (!loadFromFile()) {
        cout << "  [i] Starting fresh — no existing data file found.\n";
    }
}

Bank::~Bank() {
    saveToFile();
    for (auto* acc : accounts) delete acc;
}

// ─────────────────────────────────────────────
//  Upgrade 3: File safety helpers
// ─────────────────────────────────────────────
bool Bank::fileExists(const string& path) const {
    std::ifstream f(path);
    return f.good();
}

void Bank::createBackup() const {
    if (!fileExists(dataFile)) return;
    std::ifstream src(dataFile, std::ios::binary);
    std::ofstream dst(backupFile, std::ios::binary);
    if (!src || !dst) {
        cerr << "  [!] Warning: could not create backup file.\n";
        return;
    }
    dst << src.rdbuf();
    cout << "  [i] Backup saved to " << backupFile << "\n";
}

bool Bank::saveToFile() const {
    createBackup();   // always back up before overwriting

    std::ofstream ofs(dataFile);
    if (!ofs) {
        cerr << "  [!] ERROR: cannot write to " << dataFile
             << " — data NOT saved.\n";
        return false;
    }
    ofs << nextAccountId << "\n";
    for (const auto* acc : accounts)
        ofs << acc->serialize();
    ofs.close();

    // Verify the write succeeded
    if (!fileExists(dataFile)) {
        cerr << "  [!] ERROR: data file missing after save attempt.\n";
        return false;
    }
    return true;
}

bool Bank::loadFromFile() {
    if (!fileExists(dataFile)) {
        // Try restoring from backup
        if (fileExists(backupFile)) {
            cout << "  [!] Main data file missing — restoring from backup.\n";
            std::ifstream src(backupFile, std::ios::binary);
            std::ofstream dst(dataFile,   std::ios::binary);
            dst << src.rdbuf();
        } else {
            return false;
        }
    }

    std::ifstream ifs(dataFile);
    if (!ifs) {
        cerr << "  [!] ERROR: cannot open " << dataFile << "\n";
        return false;
    }

    // Read next ID
    string line;
    if (!std::getline(ifs, line)) return false;
    try { nextAccountId = std::stoi(line); }
    catch (...) { cerr << "  [!] Corrupt header in data file.\n"; return false; }

    while (std::getline(ifs, line)) {
        if (line.empty()) continue;

        // Header: TYPE,accNum,name,balance,pin,locked,failedAttempts
        std::istringstream hdr(line);
        string type, accNum, name, balStr, pin, lockedStr, attStr;
        std::getline(hdr, type,      ',');
        std::getline(hdr, accNum,    ',');
        std::getline(hdr, name,      ',');
        std::getline(hdr, balStr,    ',');
        std::getline(hdr, pin,       ',');
        std::getline(hdr, lockedStr, ',');
        std::getline(hdr, attStr,    ',');

        double bal = 0.0;
        bool   lk  = false;
        int    att = 0;
        try { bal = std::stod(balStr); } catch (...) {}
        try { lk  = std::stoi(lockedStr) != 0; } catch (...) {}
        try { att = std::stoi(attStr);   } catch (...) {}

        Account* acc = nullptr;
        if      (type == "Savings") acc = new SavingsAccount(accNum, name, bal, pin);
        else if (type == "Current") acc = new CurrentAccount(accNum, name, bal, pin);
        if (!acc) continue;

        acc->setLockState(lk, att);

        // Read transactions until END
        std::vector<Transaction> txs;
        while (std::getline(ifs, line) && line != "END") {
            if (line.rfind("TX:", 0) == 0) {
                try { txs.push_back(Transaction::deserialize(line.substr(3))); }
                catch (...) { cerr << "  [!] Skipping corrupt transaction record.\n"; }
            }
        }
        acc->loadHistory(txs);
        accounts.push_back(acc);
    }
    return true;
}

// ─────────────────────────────────────────────
//  Internal helpers
// ─────────────────────────────────────────────
string Bank::generateAccountNumber() {
    std::ostringstream oss;
    oss << "ACC" << std::setw(7) << std::setfill('0') << nextAccountId++;
    return oss.str();
}

Account* Bank::findAccount(const string& accNum) const {
    for (auto* acc : accounts)
        if (acc->getAccountNumber() == accNum) return acc;
    return nullptr;
}

// ─────────────────────────────────────────────
//  Public API
// ─────────────────────────────────────────────
Account* Bank::createAccount(const string& type, const string& name,
                             double initialDeposit, const string& pin) {
    // Upgrade 2: validate inputs
    if (!Validate::pin(pin)) {
        cout << "  [!] Invalid PIN — must be exactly 4 digits (e.g. 1234).\n";
        return nullptr;
    }
    if (!Validate::name(name)) {
        cout << "  [!] Invalid name — use letters and spaces only.\n";
        return nullptr;
    }
    if (!Validate::amount(initialDeposit)) {
        cout << "  [!] Initial deposit must be a positive amount.\n";
        return nullptr;
    }

    string accNum = generateAccountNumber();
    Account* acc  = nullptr;

    string t = type;
    std::transform(t.begin(), t.end(), t.begin(), ::toupper);
    if (t == "S" || t == "SAVINGS")
        acc = new SavingsAccount(accNum, name, 0.0, pin);
    else if (t == "C" || t == "CURRENT")
        acc = new CurrentAccount(accNum, name, 0.0, pin);
    else {
        cout << "  [!] Unknown account type '" << type << "'.\n";
        return nullptr;
    }

    acc->deposit(initialDeposit, "Account Opening Deposit");
    accounts.push_back(acc);
    saveToFile();

    cout << "\n  ✔  Account created successfully!\n";
    cout << "     Account Number : " << accNum << "\n";
    cout << "     Keep your PIN safe — it cannot be recovered.\n\n";
    return acc;
}

void Bank::deleteAccount(const string& accNum, const string& pin) {
    auto it = std::find_if(accounts.begin(), accounts.end(),
        [&](Account* a){ return a->getAccountNumber() == accNum; });
    if (it == accounts.end()) { cout << "  [!] Account not found.\n"; return; }
    if (!(*it)->verifyPin(pin)) return;
    delete *it;
    accounts.erase(it);
    saveToFile();
    cout << "  ✔  Account " << accNum << " deleted.\n";
}

Account* Bank::login(const string& accNum, const string& pin) {
    Account* acc = findAccount(accNum);
    if (!acc) { cout << "  [!] Account not found.\n"; return nullptr; }
    if (!acc->verifyPin(pin)) return nullptr;
    saveToFile();   // persist updated failed-attempt counter immediately
    return acc;
}

bool Bank::transfer(const string& fromAcc, const string& toAcc,
                    double amount, const string& pin) {
    Account* src = findAccount(fromAcc);
    Account* dst = findAccount(toAcc);
    if (!src) { cout << "  [!] Source account not found.\n";      return false; }
    if (!dst) { cout << "  [!] Destination account not found.\n"; return false; }
    if (!src->verifyPin(pin)) { saveToFile(); return false; }
    if (!Validate::amount(amount)) {
        cout << "  [!] Transfer amount must be positive.\n";
        return false;
    }

    string maskTo   = string(toAcc.size()   > 4 ? toAcc.size()   - 4 : 0, '*')
                    + toAcc.substr(toAcc.size()   > 4 ? toAcc.size()   - 4 : 0);
    string maskFrom = string(fromAcc.size() > 4 ? fromAcc.size() - 4 : 0, '*')
                    + fromAcc.substr(fromAcc.size() > 4 ? fromAcc.size() - 4 : 0);

    if (!src->withdraw(amount, "Transfer to " + maskTo)) return false;
    dst->deposit(amount, "Transfer from " + maskFrom);
    saveToFile();
    return true;
}

// ── Upgrade 4B: Bank summary ──
void Bank::printSummary() const {
    double total = 0.0;
    int    savings = 0, current = 0, locked = 0;
    for (const auto* acc : accounts) {
        total += acc->getBalance();
        if (acc->getAccountType() == "Savings") ++savings;
        else                                    ++current;
        if (acc->isLocked()) ++locked;
    }
    cout << "\n  ╔══════════════════════════════════════╗\n";
    cout << "  ║       Bank Summary — " << bankName << "\n";
    cout << "  ╠══════════════════════════════════════╣\n";
    cout << "  ║  Total accounts  : " << accounts.size() << "\n";
    cout << "  ║    Savings       : " << savings << "\n";
    cout << "  ║    Current       : " << current << "\n";
    cout << "  ║  Locked accounts : " << locked  << "\n";
    cout << "  ║  Total deposits  : Rs."
         << fixed << setprecision(2) << total << "\n";
    cout << "  ╚══════════════════════════════════════╝\n\n";
}

void Bank::listAllAccounts() const {
    if (accounts.empty()) { cout << "  (No accounts registered)\n"; return; }
    cout << "\n  " << string(62, '=') << "\n";
    cout << "  All Accounts — " << bankName << "\n";
    cout << "  " << string(62, '=') << "\n";
    cout << "  " << left << setw(14) << "Account No."
         << setw(20) << "Name"
         << setw(10) << "Type"
         << setw(16) << "Balance"
         << "Status\n";
    cout << "  " << string(62, '-') << "\n";
    for (const auto* acc : accounts) {
        string masked = string(acc->getAccountNumber().size() > 4
                               ? acc->getAccountNumber().size() - 4 : 0, '*')
                      + acc->getAccountNumber().substr(
                          acc->getAccountNumber().size() > 4
                          ? acc->getAccountNumber().size() - 4 : 0);
        cout << "  " << setw(14) << masked
             << setw(20) << acc->getOwnerName()
             << setw(10) << acc->getAccountType()
             << setw(16) << ("Rs." + [](double b){
                    std::ostringstream o;
                    o << std::fixed << std::setprecision(2) << b;
                    return o.str();
                }(acc->getBalance()))
             << (acc->isLocked() ? "LOCKED" : "Active") << "\n";
    }
    cout << "  " << string(62, '=') << "\n\n";
}

string Bank::getName() const { return bankName; }

// ── Find account by name (case-insensitive partial match) ──
void Bank::findByName(const std::string& query) const {
    std::string q = query;
    std::transform(q.begin(), q.end(), q.begin(), ::tolower);

    std::vector<Account*> matches;
    for (auto* acc : accounts) {
        std::string n = acc->getOwnerName();
        std::transform(n.begin(), n.end(), n.begin(), ::tolower);
        if (n.find(q) != std::string::npos)
            matches.push_back(acc);
    }

    if (matches.empty()) {
        cout << "  [!] No accounts found matching '" << query << "'.\n";
        return;
    }

    cout << "\n  ── Accounts matching \"" << query << "\" ──\n";
    cout << "  " << std::string(50, '-') << "\n";
    for (auto* acc : matches) {
        cout << "  Account Number : " << acc->getAccountNumber() << "\n";
        cout << "  Name           : " << acc->getOwnerName()     << "\n";
        cout << "  Type           : " << acc->getAccountType()   << "\n";
        cout << "  " << std::string(50, '-') << "\n";
    }
    cout << "\n  Use the Account Number above to login.\n\n";
}