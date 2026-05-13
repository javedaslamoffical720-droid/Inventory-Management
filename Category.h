#ifndef CATEGORY_H
#define CATEGORY_H

#include <string>
using namespace std;

/*
 * Category: Represents a product category (e.g., Electronics, Clothing).
 * Demonstrates Encapsulation by keeping data private with public accessors.
 */
class Category {
private:
    int categoryId;
    string categoryName;

public:
    Category();
    Category(int id, string name);

    int getId() const;
    string getName() const;
    void setName(string name);
    void displayCategory() const;
};

#endif
