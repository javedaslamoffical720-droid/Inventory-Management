#ifndef USER_H
#define USER_H

#include <string>
using namespace std;

/*
 * User: Abstract base class for all system users.
 * Demonstrates:
 *   - Encapsulation: protected members, public interface
 *   - Polymorphism: virtual displayProfile() overridden by Admin and Customer
 */
class User {
protected:
    int userId;
    string name;
    string email;
    string password;

public:
    User();
    User(int id, string name, string email, string password);
    virtual ~User() {}

    int getUserId() const;
    string getName() const;
    string getEmail() const;
    string getPassword() const;

    /* Returns "Admin" or "Customer" – used for type checking */
    virtual string getRole() const;

    /* Pure virtual – forces every derived class to implement its own profile display */
    virtual void displayProfile() const = 0;

    bool authenticate(const string& inputEmail, const string& inputPassword) const;
};

#endif
