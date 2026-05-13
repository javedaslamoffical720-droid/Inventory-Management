#include "Report.h"
#include <iostream>
#include <iomanip>

/* Combined full-system report */
void Report::showReport(const Inventory& inv,
                        const vector<Order>& orders,
                        const vector<Transaction>& transactions) const {
    generateInventoryReport(inv);
    generateSalesReport(orders);
    generateTransactionReport(transactions);
    generateLowStockReport(inv);
}

void Report::generateInventoryReport(const Inventory& inv) const {
    cout << "\n==============================\n";
    cout << "    INVENTORY REPORT\n";
    cout << "==============================\n";
    cout << "Total Products: " << inv.getProductCount() << "\n\n";
    inv.displayInventory();
}

void Report::generateSalesReport(const vector<Order>& orders) const {
    cout << "\n==============================\n";
    cout << "    SALES REPORT\n";
    cout << "==============================\n";

    if (orders.empty()) {
        cout << "  No orders recorded.\n";
        return;
    }

    double totalRevenue = 0.0;
    int delivered = 0;
    for (const auto& o : orders) {
        o.displayOrder();
        totalRevenue += o.calculateTotal();
        if (o.getStatus() == "Delivered") delivered++;
    }

    cout << fixed << setprecision(2);
    cout << "\nTotal Orders   : " << orders.size()   << "\n";
    cout << "Delivered      : " << delivered         << "\n";
    cout << "Total Revenue  : $" << totalRevenue     << "\n";
}

void Report::generateTransactionReport(const vector<Transaction>& transactions) const {
    cout << "\n==============================\n";
    cout << "    TRANSACTION REPORT\n";
    cout << "==============================\n";

    if (transactions.empty()) {
        cout << "  No transactions recorded.\n";
        return;
    }

    double total = 0.0;
    for (const auto& t : transactions) {
        t.displayTransaction();
        total += t.getAmount();
    }

    cout << fixed << setprecision(2);
    cout << "\nTotal Transactions : " << transactions.size() << "\n";
    cout << "Total Amount       : $" << total << "\n";
}

void Report::generateLowStockReport(const Inventory& inv, int threshold) const {
    cout << "\n==============================\n";
    cout << "    LOW STOCK ALERT  (<=  " << threshold << " units)\n";
    cout << "==============================\n";

    bool found = false;
    for (const auto& p : inv.getProducts()) {
        if (p.getQuantity() <= threshold) {
            p.displayProduct();
            found = true;
        }
    }
    if (!found)
        cout << "  All products are sufficiently stocked.\n";
}
