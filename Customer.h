#ifndef CUSTOMER_H
#define CUSTOMER_H

#include "User.h"

/*
 * Customer: Inherits from User (IS-A relationship).
 * Adds address and loyaltyPoints – specific to customers only.
 */
class Customer : public User {
private:
    string address;
    int loyaltyPoints;

public:
    Customer();
    Customer(int id, string name, string email, string password, string address);

    string getAddress() const;
    int getLoyaltyPoints() const;
    void addLoyaltyPoints(int pts);

    string getRole() const override;
    void displayProfile() const override;
};

#endif
