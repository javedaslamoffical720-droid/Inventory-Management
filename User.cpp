#include "User.h"
#include <iostream>

User::User() : userId(0), name(""), email(""), password("") {}

User::User(int id, string name, string email, string password)
    : userId(id), name(name), email(email), password(password) {}

int User::getUserId() const { return userId; }
string User::getName() const { return name; }
string User::getEmail() const { return email; }
string User::getPassword() const { return password; }

string User::getRole() const { return "User"; }

bool User::authenticate(const string& inputEmail, const string& inputPassword) const {
    return (email == inputEmail && password == inputPassword);
}
