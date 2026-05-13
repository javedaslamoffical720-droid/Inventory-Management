#include "OrderItem.h"
#include <iostream>
#include <iomanip>

OrderItem::OrderItem()
    : productId(0), productName(""), unitPrice(0.0), quantity(0) {}

OrderItem::OrderItem(const Product& product, int qty)
    : productId(product.getId()), productName(product.getName()),
      unitPrice(product.getPrice()), quantity(qty) {}

OrderItem::OrderItem(int pid, string pname, double price, int qty)
    : productId(pid), productName(pname), unitPrice(price), quantity(qty) {}

int    OrderItem::getProductId() const   { return productId; }
string OrderItem::getProductName() const { return productName; }
double OrderItem::getUnitPrice() const   { return unitPrice; }
int    OrderItem::getQuantity() const    { return quantity; }

double OrderItem::calculateSubtotal() const {
    return unitPrice * quantity;
}

void OrderItem::display() const {
    cout << fixed << setprecision(2);
    cout << "    -> " << productName
         << " (ID:" << productId << ")"
         << "  Qty: " << quantity
         << "  @$"   << unitPrice
         << "  = $"  << calculateSubtotal()
         << "\n";
}
