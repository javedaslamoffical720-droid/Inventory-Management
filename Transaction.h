#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
using namespace std;

/*
 * Transaction: Records a financial event tied to a completed order.
 * Demonstrates Association – Transaction is associated with Order via orderId
 * (it uses the order total but does not own the Order object).
 */
class Transaction {
private:
    int transactionId;
    int orderId;           // Association: linked to an Order
    string type;           // e.g. "Online Purchase", "Refund"
    double amount;
    string date;

public:
    Transaction();
    Transaction(int id, int orderId, const string& type, double amount, const string& date);

    int    getTransactionId() const;
    int    getOrderId() const;
    string getType() const;
    double getAmount() const;
    string getDate() const;

    void displayTransaction() const;
};

#endif
