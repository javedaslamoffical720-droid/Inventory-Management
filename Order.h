#ifndef ORDER_H
#define ORDER_H

#include <vector>
#include <string>
#include "OrderItem.h"
#include "Product.h"
using namespace std;

/*
 * Order: Represents a customer purchase.
 * Demonstrates Composition – Order HAS-A list of OrderItems (owned),
 * and Association – Order references Customer data by value (id + name).
 */
class Order {
private:
    int orderId;
    int customerId;
    string customerName;
    string orderDate;
    string status;           // Pending | Confirmed | Shipped | Delivered | Cancelled
    vector<OrderItem> items; // Composition: Order owns its OrderItems

public:
    Order();
    Order(int id, int custId, const string& custName, const string& date);

    void addItem(const Product& product, int qty);
    double calculateTotal() const;

    int    getOrderId() const;
    int    getCustomerId() const;
    string getCustomerName() const;
    string getOrderDate() const;
    string getStatus() const;
    void   setStatus(const string& s);

    const vector<OrderItem>& getItems() const;

    void displayOrder() const;
};

#endif
