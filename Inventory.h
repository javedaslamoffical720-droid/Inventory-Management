#ifndef INVENTORY_H
#define INVENTORY_H

#include <vector>
#include "Product.h"
using namespace std;

/*
 * Inventory: Manages the collection of all products in the system.
 * Demonstrates Composition – Inventory HAS-A collection of Products.
 * Products are owned by the Inventory; they cease to exist without it.
 */
class Inventory {
private:
    vector<Product> products;   // Composition: Inventory owns its Products
    int nextProductId;

public:
    Inventory();

    void addProduct(const Product& p);
    bool removeProduct(int productId);

    Product* searchProduct(int id);
    Product* searchProductByName(const string& name);

    bool updateStock(int productId, int newQty);

    /* Read-only access to all products (for file saving, reports, etc.) */
    const vector<Product>& getProducts() const;

    int getNextProductId();
    int getProductCount() const;
    void displayInventory() const;
};

#endif
