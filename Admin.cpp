#include "Admin.h"
#include <iostream>

Admin::Admin() : User(), department("General") {}

Admin::Admin(int id, string name, string email, string password, string dept)
    : User(id, name, email, password), department(dept) {}

string Admin::getDepartment() const { return department; }

string Admin::getRole() const { return "Admin"; }

void Admin::displayProfile() const {
    cout << "=============================\n";
    cout << "[ADMIN PROFILE]\n";
    cout << "ID         : " << userId     << "\n";
    cout << "Name       : " << name       << "\n";
    cout << "Email      : " << email      << "\n";
    cout << "Department : " << department << "\n";
    cout << "=============================\n";
}
