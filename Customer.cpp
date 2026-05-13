#include "Customer.h"
#include <iostream>

Customer::Customer() : User(), address(""), loyaltyPoints(0) {}

Customer::Customer(int id, string name, string email, string password, string addr)
    : User(id, name, email, password), address(addr), loyaltyPoints(0) {}

string Customer::getAddress() const { return address; }
int Customer::getLoyaltyPoints() const { return loyaltyPoints; }

void Customer::addLoyaltyPoints(int pts) {
    loyaltyPoints += pts;
}

string Customer::getRole() const { return "Customer"; }

void Customer::displayProfile() const {
    cout << "=============================\n";
    cout << "[CUSTOMER PROFILE]\n";
    cout << "ID             : " << userId        << "\n";
    cout << "Name           : " << name          << "\n";
    cout << "Email          : " << email         << "\n";
    cout << "Address        : " << address       << "\n";
    cout << "Loyalty Points : " << loyaltyPoints << "\n";
    cout << "=============================\n";
}
