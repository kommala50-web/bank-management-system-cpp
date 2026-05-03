#include "Transaction.h"
#include <sstream>
#include <iomanip>
#include <ctime>

static std::string currentTimestamp() {
    time_t now = time(nullptr);
    char buf[20];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&now));
    return std::string(buf);
}

Transaction::Transaction() : amount(0.0), balanceAfter(0.0) {}

Transaction::Transaction(const std::string& t, double amt,
                         double bal, const std::string& desc)
    : type(t), amount(amt), balanceAfter(bal),
      timestamp(currentTimestamp()), description(desc) {}

std::string Transaction::serialize() const {
    std::ostringstream oss;
    oss << type << "|" << std::fixed << std::setprecision(2)
        << amount << "|" << balanceAfter << "|"
        << timestamp << "|" << description;
    return oss.str();
}

Transaction Transaction::deserialize(const std::string& line) {
    Transaction tx;
    std::istringstream iss(line);
    std::string token;
    std::getline(iss, tx.type,        '|');
    std::getline(iss, token,          '|'); tx.amount       = std::stod(token);
    std::getline(iss, token,          '|'); tx.balanceAfter = std::stod(token);
    std::getline(iss, tx.timestamp,   '|');
    std::getline(iss, tx.description, '|');
    return tx;
}