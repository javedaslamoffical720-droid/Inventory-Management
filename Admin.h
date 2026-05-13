#ifndef ADMIN_H
#define ADMIN_H

#include "User.h"

/*
 * Admin: Inherits from User (IS-A relationship).
 * Overrides displayProfile() to demonstrate Runtime Polymorphism.
 */
class Admin : public User {
private:
    string department;

public:
    Admin();
    Admin(int id, string name, string email, string password, string department = "General");

    string getDepartment() const;
    string getRole() const override;
    void displayProfile() const override;
};

#endif
