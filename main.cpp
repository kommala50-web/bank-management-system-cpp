#include "Bank.h"
#include <iostream>
#include <string>

using std::string;
using std::cout;
using std::cin;

string trim(const string& s) {
    size_t start = s.find_first_not_of(" \t");
    size_t end   = s.find_last_not_of(" \t");
    if (start == string::npos) return "";
    return s.substr(start, end - start + 1);
}

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void printHeader(const string& bankName) {
    cout << "\n";
    cout << "  ╔══════════════════════════════════════════╗\n";
    cout << "  ║     " << bankName;
    int pad = 38 - (int)bankName.size();
    for (int i = 0; i < pad; ++i) cout << ' ';
    cout << "║\n";
    cout << "  ║         Bank Management System           ║\n";
    cout << "  ╚══════════════════════════════════════════╝\n\n";
}

void printMainMenu() {
    cout << "  ┌──────────────────────────────────┐\n";
    cout << "  │           MAIN MENU              │\n";
    cout << "  ├──────────────────────────────────┤\n";
    cout << "  │  1. Create New Account           │\n";
    cout << "  │  2. Login to Account             │\n";
    cout << "  │  3. Find My Account Number       │\n";
    cout << "  │  4. Fund Transfer                │\n";
    cout << "  │  5. List All Accounts            │\n";
    cout << "  │  6. Bank Summary                 │\n";
    cout << "  │  7. Delete Account               │\n";
    cout << "  │  0. Exit                         │\n";
    cout << "  └──────────────────────────────────┘\n";
    cout << "  Choice: ";
}

void printAccountMenu(const string& name) {
    cout << "\n  Welcome, " << name << "!\n\n";
    cout << "  ┌──────────────────────────────────┐\n";
    cout << "  │          ACCOUNT MENU            │\n";
    cout << "  ├──────────────────────────────────┤\n";
    cout << "  │  1. Check Balance                │\n";
    cout << "  │  2. Deposit                      │\n";
    cout << "  │  3. Withdraw                     │\n";
    cout << "  │  4. Full Statement               │\n";
    cout << "  │  5. View Deposits Only           │\n";
    cout << "  │  6. View Withdrawals Only        │\n";
    cout << "  │  0. Logout                       │\n";
    cout << "  └──────────────────────────────────┘\n";
    cout << "  Choice: ";
}

string getInput(const string& prompt) {
    string input;
    cout << "  " << prompt;
    std::getline(cin, input);
    return input;
}

double getAmount(const string& prompt) {
    while (true) {
        cout << "  " << prompt;
        string s;
        std::getline(cin, s);
        if (s.empty()) { cout << "  [!] Please enter an amount.\n"; continue; }
        try {
            double v = std::stod(s);
            if (v > 0.0) return v;
            cout << "  [!] Amount must be greater than zero.\n";
        } catch (...) {
            cout << "  [!] Invalid — enter a number like 500 or 1500.50\n";
        }
    }
}

string getPin(const string& prompt = "PIN (4 digits): ") {
    while (true) {
        string p = getInput(prompt);
        if (Validate::pin(p)) return p;
        cout << "  [!] PIN must be exactly 4 digits (0-9). Try again.\n";
    }
}

int main() {
    system("chcp 65001 > nul");
    Bank bank("National Trust Bank");

    while (true) {
        clearScreen();
        printHeader(bank.getName());
        printMainMenu();

        string choice;
        std::getline(cin, choice);

        if (choice == "1") {
            clearScreen(); printHeader(bank.getName());
            cout << "  ── New Account Registration ──\n\n";
            string name = getInput("Full Name (letters only)          : ");
            string type;
            while (type != "S" && type != "C") {
                type = getInput("Account Type  S=Savings / C=Current : ");
                if (!type.empty()) type[0] = (char)toupper(type[0]);
                if (type != "S" && type != "C")
                    cout << "  [!] Please enter S or C.\n";
            }
            double initial = getAmount("Initial Deposit (Rs.)             : ");
            string pin     = getPin   ("Set PIN (4 digits)                : ");
            bank.createAccount(type, name, initial, pin);
            cout << "  ★  IMPORTANT — Write down your Account Number above to login later!\n";
            getInput("\n  Press Enter to continue...");
        }

        else if (choice == "2") {
            clearScreen(); printHeader(bank.getName());
            cout << "  ── Account Login ──\n";
            cout << "  Tip: Don't know your number? Go back and use option 3.\n\n";
            string accNum = trim(getInput("Account Number : "));
            string pin    = trim(getInput("PIN            : "));
            
            Account* acc = bank.login(accNum, pin);
            if (!acc) { getInput("Press Enter to continue..."); continue; }
            while (true) {
                clearScreen(); printHeader(bank.getName());
                printAccountMenu(acc->getOwnerName());
                string op; std::getline(cin, op);
                if      (op == "1") { acc->displayBalance();                        getInput("Press Enter..."); }
                else if (op == "2") { acc->deposit(getAmount("Deposit (Rs.): "));   getInput("Press Enter..."); }
                else if (op == "3") { acc->withdraw(getAmount("Withdraw (Rs.): ")); getInput("Press Enter..."); }
                else if (op == "4") { acc->printStatement();                        getInput("Press Enter..."); }
                else if (op == "5") { acc->printFiltered("DEPOSIT");                getInput("Press Enter..."); }
                else if (op == "6") { acc->printFiltered("WITHDRAWAL");             getInput("Press Enter..."); }
                else if (op == "0") break;
            }
        }

        else if (choice == "3") {
            clearScreen(); printHeader(bank.getName());
            cout << "  ── Find My Account Number ──\n\n";
            cout << "  Enter your name (or just part of it) to look up your account.\n\n";
            string name = getInput("Your Name : ");
            bank.findByName(name);
            getInput("Press Enter to continue...");
        }

        else if (choice == "4") {
            clearScreen(); printHeader(bank.getName());
            cout << "  ── Fund Transfer ──\n\n";
            string from = trim(getInput("From Account Number   : "));
            string to   = trim(getInput("To   Account Number   : "));
            double amt  = getAmount("Transfer Amount (Rs.) : ");
            string pin  = trim(getInput("Your PIN (4 digits)   : "));
            bank.transfer(from, to, amt, pin);
            getInput("Press Enter to continue...");
        }

        else if (choice == "5") {
            clearScreen(); printHeader(bank.getName());
            bank.listAllAccounts();
            getInput("Press Enter to continue...");
        }

        else if (choice == "6") {
            clearScreen(); printHeader(bank.getName());
            bank.printSummary();
            getInput("Press Enter to continue...");
        }

        else if (choice == "7") {
            clearScreen(); printHeader(bank.getName());
            cout << "  ── Delete Account ──\n\n";
            cout << "  [!] This action is IRREVERSIBLE.\n\n";
            string accNum = trim(getInput("Account Number : "));
            string pin    = trim(getInput("PIN            : "));
            bank.deleteAccount(accNum, pin);
            getInput("Press Enter to continue...");
        }

        else if (choice == "0") {
            cout << "\n  Data saved. Goodbye!\n\n";
            break;
        }
    }
    return 0;
}