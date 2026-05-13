#include "Inventory.h"
#include <iostream>

Inventory::Inventory() : nextProductId(101) {}

void Inventory::addProduct(const Product& p) {
    products.push_back(p);
    /* Keep the auto-increment ID ahead of any manually set ID */
    if (p.getId() >= nextProductId)
        nextProductId = p.getId() + 1;
}

bool Inventory::removeProduct(int productId) {
    for (auto it = products.begin(); it != products.end(); ++it) {
        if (it->getId() == productId) {
            products.erase(it);
            return true;
        }
    }
    return false;
}

Product* Inventory::searchProduct(int id) {
    for (auto& p : products)
        if (p.getId() == id)
            return &p;
    return nullptr;
}

Product* Inventory::searchProductByName(const string& name) {
    for (auto& p : products)
        if (p.getName() == name)
            return &p;
    return nullptr;
}

bool Inventory::updateStock(int productId, int newQty) {
    Product* p = searchProduct(productId);
    if (p) {
        p->setQuantity(newQty);
        return true;
    }
    return false;
}

const vector<Product>& Inventory::getProducts() const {
    return products;
}

int Inventory::getNextProductId() {
    return nextProductId++;
}

int Inventory::getProductCount() const {
    return (int)products.size();
}

void Inventory::displayInventory() const {
    if (products.empty()) {
        cout << "  (Inventory is empty)\n";
        return;
    }
    for (const auto& p : products)
        p.displayProduct();
}
