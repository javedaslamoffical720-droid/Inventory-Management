#include "Transaction.h"
#include <iostream>
#include <iomanip>

Transaction::Transaction()
    : transactionId(0), orderId(0), type(""), amount(0.0), date("") {}

Transaction::Transaction(int id, int oid, const string& t, double amt, const string& d)
    : transactionId(id), orderId(oid), type(t), amount(amt), date(d) {}

int    Transaction::getTransactionId() const { return transactionId; }
int    Transaction::getOrderId() const       { return orderId; }
string Transaction::getType() const          { return type; }
double Transaction::getAmount() const        { return amount; }
string Transaction::getDate() const          { return date; }

void Transaction::displayTransaction() const {
    cout << fixed << setprecision(2);
    cout << "[TXN #" << transactionId << "]"
         << "  Order: "  << orderId
         << "  Type: "   << type
         << "  Amount: $"<< amount
         << "  Date: "   << date
         << "\n";
}
