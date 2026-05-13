#include "Supplier.h"
#include <iostream>

Supplier::Supplier() : supplierId(0), supplierName("Unknown"), contact("N/A") {}

Supplier::Supplier(int id, string name, string contact)
    : supplierId(id), supplierName(name), contact(contact) {}

int Supplier::getId() const {
    return supplierId;
}

string Supplier::getName() const {
    return supplierName;
}

string Supplier::getContact() const {
    return contact;
}

void Supplier::displaySupplier() const {
    cout << "Supplier [" << supplierId << "]: "
         << supplierName << " | Contact: " << contact << endl;
}
