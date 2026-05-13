#ifndef SUPPLIER_H
#define SUPPLIER_H

#include <string>
using namespace std;

/*
 * Supplier: Represents a product vendor/supplier.
 * Demonstrates Encapsulation – all data members are private.
 */
class Supplier {
private:
    int supplierId;
    string supplierName;
    string contact;

public:
    Supplier();
    Supplier(int id, string name, string contact);

    int getId() const;
    string getName() const;
    string getContact() const;
    void displaySupplier() const;
};

#endif
