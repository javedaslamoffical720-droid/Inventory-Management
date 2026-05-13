#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>
#include "Category.h"
#include "Supplier.h"
using namespace std;

/*
 * Product: Core inventory entity.
 * Demonstrates Aggregation – Product stores Category and Supplier by value,
 * meaning a product "belongs to" a category and is "provided by" a supplier.
 */
class Product {
private:
    int productId;
    string productName;
    double price;
    int quantity;
    Category category;   // Aggregation: product belongs-to a category
    Supplier supplier;   // Aggregation: product is supplied-by a supplier

public:
    Product();
    Product(int id, string name, double price, int qty, Category cat, Supplier sup);

    int getId() const;
    string getName() const;
    double getPrice() const;
    int getQuantity() const;
    Category getCategory() const;
    Supplier getSupplier() const;

    void setPrice(double price);
    void setQuantity(int qty);

    void displayProduct() const;
};

#endif
