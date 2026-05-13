#include "Order.h"
#include <iostream>
#include <iomanip>

Order::Order()
    : orderId(0), customerId(0), customerName(""), orderDate(""), status("Pending") {}

Order::Order(int id, int custId, const string& custName, const string& date)
    : orderId(id), customerId(custId), customerName(custName),
      orderDate(date), status("Pending") {}

void Order::addItem(const Product& product, int qty) {
    items.push_back(OrderItem(product, qty));
}

double Order::calculateTotal() const {
    double total = 0.0;
    for (const auto& item : items)
        total += item.calculateSubtotal();
    return total;
}

int    Order::getOrderId() const       { return orderId; }
int    Order::getCustomerId() const    { return customerId; }
string Order::getCustomerName() const  { return customerName; }
string Order::getOrderDate() const     { return orderDate; }
string Order::getStatus() const        { return status; }
void   Order::setStatus(const string& s) { status = s; }

const vector<OrderItem>& Order::getItems() const { return items; }

void Order::displayOrder() const {
    cout << fixed << setprecision(2);
    cout << "------------------------------\n";
    cout << "Order ID   : " << orderId      << "\n";
    cout << "Customer   : " << customerName << " (ID: " << customerId << ")\n";
    cout << "Date       : " << orderDate    << "\n";
    cout << "Status     : " << status       << "\n";
    cout << "Items:\n";
    for (const auto& item : items)
        item.display();
    cout << "------------------------------\n";
    cout << "  Grand Total: $" << calculateTotal() << "\n";
    cout << "------------------------------\n";
}
