#ifndef REPORT_H
#define REPORT_H

#include <vector>
#include "Inventory.h"
#include "Order.h"
#include "Transaction.h"
using namespace std;

/*
 * Report: Utility class for generating management summaries.
 * Demonstrates Association – Report uses Inventory, Order, and Transaction
 * objects but does not own them.
 */
class Report {
public:
    void showReport(const Inventory& inv,
                    const vector<Order>& orders,
                    const vector<Transaction>& transactions) const;

    void generateInventoryReport(const Inventory& inv) const;
    void generateSalesReport(const vector<Order>& orders) const;
    void generateTransactionReport(const vector<Transaction>& transactions) const;
    void generateLowStockReport(const Inventory& inv, int threshold = 5) const;
};

#endif
