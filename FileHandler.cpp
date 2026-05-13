#include "FileHandler.h"
#include <iostream>

/* ---- File name constants ---- */
const string FileHandler::PRODUCTS_FILE     = "products.dat";
const string FileHandler::CUSTOMERS_FILE    = "customers.dat";
const string FileHandler::ADMINS_FILE       = "admins.dat";
const string FileHandler::ORDERS_FILE       = "orders.dat";
const string FileHandler::TRANSACTIONS_FILE = "transactions.dat";

/* ===== INVENTORY ===== */

void FileHandler::saveInventory(const Inventory& inv) {
    ofstream file(PRODUCTS_FILE);
    if (!file.is_open()) {
        cerr << "ERROR: Cannot open " << PRODUCTS_FILE << " for writing.\n";
        return;
    }

    for (const auto& p : inv.getProducts()) {
        file << p.getId()                 << "|"
             << p.getName()               << "|"
             << p.getPrice()              << "|"
             << p.getQuantity()           << "|"
             << p.getCategory().getId()   << "|"
             << p.getCategory().getName() << "|"
             << p.getSupplier().getId()   << "|"
             << p.getSupplier().getName() << "|"
             << p.getSupplier().getContact()
             << "\n";
    }
    file.close();
}

bool FileHandler::loadInventory(Inventory& inv) {
    ifstream file(PRODUCTS_FILE);
    if (!file.is_open()) return false;

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string tok;
        vector<string> fields;
        while (getline(ss, tok, '|'))
            fields.push_back(tok);

        if (fields.size() < 9) continue;

        int    pid      = stoi(fields[0]);
        string pname    = fields[1];
        double price    = stod(fields[2]);
        int    qty      = stoi(fields[3]);
        int    catId    = stoi(fields[4]);
        string catName  = fields[5];
        int    supId    = stoi(fields[6]);
        string supName  = fields[7];
        string supCont  = fields[8];

        Category cat(catId, catName);
        Supplier sup(supId, supName, supCont);
        Product  p(pid, pname, price, qty, cat, sup);
        inv.addProduct(p);
    }
    file.close();
    return true;
}

/* ===== CUSTOMERS ===== */

void FileHandler::saveCustomers(const vector<Customer>& customers) {
    ofstream file(CUSTOMERS_FILE);
    if (!file.is_open()) {
        cerr << "ERROR: Cannot open " << CUSTOMERS_FILE << " for writing.\n";
        return;
    }

    for (const auto& c : customers) {
        file << c.getUserId()       << "|"
             << c.getName()         << "|"
             << c.getEmail()        << "|"
             << c.getPassword()     << "|"
             << c.getAddress()
             << "\n";
    }
    file.close();
}

bool FileHandler::loadCustomers(vector<Customer>& customers) {
    ifstream file(CUSTOMERS_FILE);
    if (!file.is_open()) return false;

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string tok;
        vector<string> fields;
        while (getline(ss, tok, '|'))
            fields.push_back(tok);

        if (fields.size() < 5) continue;

        Customer c(stoi(fields[0]), fields[1], fields[2], fields[3], fields[4]);
        customers.push_back(c);
    }
    file.close();
    return true;
}

/* ===== ADMINS ===== */

void FileHandler::saveAdmins(const vector<Admin>& admins) {
    ofstream file(ADMINS_FILE);
    if (!file.is_open()) {
        cerr << "ERROR: Cannot open " << ADMINS_FILE << " for writing.\n";
        return;
    }

    for (const auto& a : admins) {
        file << a.getUserId()     << "|"
             << a.getName()       << "|"
             << a.getEmail()      << "|"
             << a.getPassword()   << "|"
             << a.getDepartment()
             << "\n";
    }
    file.close();
}

bool FileHandler::loadAdmins(vector<Admin>& admins) {
    ifstream file(ADMINS_FILE);
    if (!file.is_open()) return false;

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string tok;
        vector<string> fields;
        while (getline(ss, tok, '|'))
            fields.push_back(tok);

        if (fields.size() < 5) continue;

        Admin a(stoi(fields[0]), fields[1], fields[2], fields[3], fields[4]);
        admins.push_back(a);
    }
    file.close();
    return true;
}

/* ===== ORDERS ===== */

void FileHandler::saveOrders(const vector<Order>& orders) {
    ofstream file(ORDERS_FILE);
    if (!file.is_open()) {
        cerr << "ERROR: Cannot open " << ORDERS_FILE << " for writing.\n";
        return;
    }

    for (const auto& o : orders) {
        /* Header line for each order */
        file << "ORDER|" << o.getOrderId()      << "|"
             << o.getCustomerId()               << "|"
             << o.getCustomerName()             << "|"
             << o.getOrderDate()                << "|"
             << o.getStatus()                   << "\n";

        /* One ITEM line per order item */
        for (const auto& item : o.getItems()) {
            file << "ITEM|" << item.getProductId()  << "|"
                 << item.getProductName()            << "|"
                 << item.getUnitPrice()              << "|"
                 << item.getQuantity()               << "\n";
        }
        file << "ENDORDER\n";
    }
    file.close();
}

bool FileHandler::loadOrders(vector<Order>& orders) {
    ifstream file(ORDERS_FILE);
    if (!file.is_open()) return false;

    string line;
    Order* current = nullptr;

    while (getline(file, line)) {
        if (line.empty()) continue;

        if (line.substr(0, 6) == "ORDER|") {
            /* Parse order header */
            stringstream ss(line.substr(6));
            vector<string> fields;
            string tok;
            while (getline(ss, tok, '|'))
                fields.push_back(tok);

            if (fields.size() < 5) continue;

            orders.push_back(Order(stoi(fields[0]), stoi(fields[1]),
                                   fields[2], fields[3]));
            orders.back().setStatus(fields[4]);
            current = &orders.back();

        } else if (line.substr(0, 5) == "ITEM|" && current) {
            /* Parse each item line */
            stringstream ss(line.substr(5));
            vector<string> fields;
            string tok;
            while (getline(ss, tok, '|'))
                fields.push_back(tok);

            if (fields.size() < 4) continue;

            /* Re-build a temporary Product to construct OrderItem via snapshot ctor */
            Category dummyCat;
            Supplier dummySup;
            Product  snap(stoi(fields[0]), fields[1], stod(fields[2]), 0, dummyCat, dummySup);
            current->addItem(snap, stoi(fields[3]));

        } else if (line == "ENDORDER") {
            current = nullptr;
        }
    }
    file.close();
    return true;
}

/* ===== TRANSACTIONS ===== */

void FileHandler::saveTransactions(const vector<Transaction>& transactions) {
    ofstream file(TRANSACTIONS_FILE);
    if (!file.is_open()) {
        cerr << "ERROR: Cannot open " << TRANSACTIONS_FILE << " for writing.\n";
        return;
    }

    for (const auto& t : transactions) {
        file << t.getTransactionId() << "|"
             << t.getOrderId()       << "|"
             << t.getType()          << "|"
             << t.getAmount()        << "|"
             << t.getDate()
             << "\n";
    }
    file.close();
}

bool FileHandler::loadTransactions(vector<Transaction>& transactions) {
    ifstream file(TRANSACTIONS_FILE);
    if (!file.is_open()) return false;

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        vector<string> fields;
        string tok;
        while (getline(ss, tok, '|'))
            fields.push_back(tok);

        if (fields.size() < 5) continue;

        Transaction t(stoi(fields[0]), stoi(fields[1]), fields[2],
                      stod(fields[3]), fields[4]);
        transactions.push_back(t);
    }
    file.close();
    return true;
}

/* ===== SAVE ALL ===== */

void FileHandler::saveAll(const Inventory& inv,
                          const vector<Customer>& customers,
                          const vector<Admin>& admins,
                          const vector<Order>& orders,
                          const vector<Transaction>& transactions) {
    saveInventory(inv);
    saveCustomers(customers);
    saveAdmins(admins);
    saveOrders(orders);
    saveTransactions(transactions);
    cout << "\n[System] All data saved to files.\n";
}
