#ifndef ORDERITEM_H
#define ORDERITEM_H

#include <string>
#include "Product.h"
using namespace std;

/*
 * OrderItem: A single line-item inside an Order.
 * Stores a snapshot of the product data at time of purchase
 * (price/name won't change if the product is later edited).
 */
class OrderItem {
private:
    int productId;
    string productName;
    double unitPrice;
    int quantity;

public:
    OrderItem();
    OrderItem(const Product& product, int qty);

    /* Used when loading from file */
    OrderItem(int pid, string pname, double price, int qty);

    int getProductId() const;
    string getProductName() const;
    double getUnitPrice() const;
    int getQuantity() const;

    double calculateSubtotal() const;
    void display() const;
};

#endif
