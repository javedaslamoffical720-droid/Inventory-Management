#include "Category.h"
#include <iostream>

Category::Category() : categoryId(0), categoryName("Uncategorized") {}

Category::Category(int id, string name) : categoryId(id), categoryName(name) {}

int Category::getId() const {
    return categoryId;
}

string Category::getName() const {
    return categoryName;
}

void Category::setName(string name) {
    categoryName = name;
}

void Category::displayCategory() const {
    cout << "Category [" << categoryId << "]: " << categoryName << endl;
}
