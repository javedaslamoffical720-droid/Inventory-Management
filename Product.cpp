#include "Product.h"
#include <iostream>
#include <iomanip>

Product::Product()
    : productId(0), productName(""), price(0.0), quantity(0) {}

Product::Product(int id, string name, double price, int qty, Category cat, Supplier sup)
    : productId(id), productName(name), price(price), quantity(qty),
      category(cat), supplier(sup) {}

int Product::getId() const         { return productId; }
string Product::getName() const    { return productName; }
double Product::getPrice() const   { return price; }
int Product::getQuantity() const   { return quantity; }
Category Product::getCategory() const { return category; }
Supplier Product::getSupplier() const { return supplier; }

void Product::setPrice(double p)   { price = p; }
void Product::setQuantity(int q)   { quantity = q; }

void Product::displayProduct() const {
    cout << fixed << setprecision(2);
    cout << "  ID: "       << productId
         << " | Name: "    << productName
         << " | Price: $"  << price
         << " | Stock: "   << quantity
         << " | Category: "<< category.getName()
         << " | Supplier: "<< supplier.getName()
         << "\n";
}
