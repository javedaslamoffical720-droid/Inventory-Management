/*
 * =========================================================
 *  Inventory & Order Management System
 *  Course  : Object Oriented Programming
 *  Semester: Spring 2026
 *  Author  : Muhammad Javed Aslam
 *
 *  OOP Concepts Demonstrated:
 *    1. Encapsulation  – private data with public accessors
 *    2. Inheritance    – Admin and Customer inherit from User
 *    3. Polymorphism   – virtual displayProfile() called on User*
 *    4. Composition    – Inventory owns Products; Order owns OrderItems
 *    5. Aggregation    – Product references Category and Supplier
 *    6. Association    – Transaction linked to Order by orderId
 *    7. File Handling  – all data persisted in .dat files
 * =========================================================
 */

#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <ctime>

#include "Inventory.h"
#include "Order.h"
#include "Transaction.h"
#include "Report.h"
#include "Customer.h"
#include "Admin.h"
#include "FileHandler.h"

using namespace std;

/* ---- Global data stores ---- */
Inventory            inventory;
vector<Order>        orders;
vector<Transaction>  transactions;
vector<Customer>     customers;
vector<Admin>        admins;

/* ---- ID counters (adjusted after file load) ---- */
int nextOrderId       = 1001;
int nextTransactionId = 9001;
int nextCustomerId    = 501;
int nextAdminId       = 1;

/* ---- Utility ---- */

string getCurrentDate() {
    time_t t   = time(nullptr);
    tm*    now = localtime(&t);
    char   buf[20];
    strftime(buf, sizeof(buf), "%Y-%m-%d", now);
    return string(buf);
}

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void printDivider() {
    cout << "============================================================\n";
}

/* ---- Seed default data (first run) ---- */
void seedData() {
    Category electronics(1, "Electronics");
    Category clothing   (2, "Clothing");
    Category groceries  (3, "Groceries");

    Supplier techVendor (1, "Global Tech Distribution", "+92-300-1234567");
    Supplier fashionCo  (2, "Fashion Forward Ltd",      "+92-321-9876543");
    Supplier freshFoods (3, "Fresh Supplies Co.",        "+92-333-4567890");

    inventory.addProduct(Product(101, "Laptop",             1200.50, 10, electronics, techVendor));
    inventory.addProduct(Product(102, "Smartphone",          799.99, 25, electronics, techVendor));
    inventory.addProduct(Product(103, "Wireless Headphones", 150.00, 50, electronics, techVendor));
    inventory.addProduct(Product(104, "T-Shirt",              25.00,  3, clothing,    fashionCo));
    inventory.addProduct(Product(105, "Rice (5kg)",            8.50, 100, groceries,   freshFoods));

    /* Default admin account */
    admins.push_back(Admin(1, "System Admin", "admin@store.com", "admin123", "Management"));

    /* Default customer */
    customers.push_back(Customer(501, "Muhammad Javed Aslam",
                                 "javed@email.com", "pass123", "Islamabad, PK"));

    nextAdminId    = 2;
    nextCustomerId = 502;
    cout << "[System] Default data loaded.\n";
}

/* ---- Load / Save wrappers ---- */

void loadAllData() {
    bool invLoaded = FileHandler::loadInventory(inventory);
    bool cusLoaded = FileHandler::loadCustomers(customers);
    bool admLoaded = FileHandler::loadAdmins(admins);
    FileHandler::loadOrders(orders);
    FileHandler::loadTransactions(transactions);

    if (!invLoaded && !cusLoaded && !admLoaded) {
        /* No existing files – first run, seed demo data */
        seedData();
    } else {
        /* Recalculate ID counters from loaded data */
        for (const auto& c : customers)
            if (c.getUserId() >= nextCustomerId)
                nextCustomerId = c.getUserId() + 1;

        for (const auto& a : admins)
            if (a.getUserId() >= nextAdminId)
                nextAdminId = a.getUserId() + 1;

        for (const auto& o : orders)
            if (o.getOrderId() >= nextOrderId)
                nextOrderId = o.getOrderId() + 1;

        for (const auto& t : transactions)
            if (t.getTransactionId() >= nextTransactionId)
                nextTransactionId = t.getTransactionId() + 1;

        cout << "[System] Data loaded from files.\n";
    }
}

void saveAllData() {
    FileHandler::saveAll(inventory, customers, admins, orders, transactions);
}

/* ==============================================================
 *  ADMIN MENU
 * ============================================================== */

void adminAddProduct() {
    cout << "\n-- Add New Product --\n";
    string name, catName, supName, supContact;
    double price;
    int qty;

    clearInput();
    cout << "Product Name  : "; getline(cin, name);
    cout << "Price ($)     : "; cin >> price;
    cout << "Initial Stock : "; cin >> qty;
    clearInput();
    cout << "Category Name : "; getline(cin, catName);
    cout << "Supplier Name : "; getline(cin, supName);
    cout << "Supplier Phone: "; getline(cin, supContact);

    int pid = inventory.getNextProductId();
    Category cat(pid, catName);          // use product id as category id for simplicity
    Supplier sup(pid, supName, supContact);
    Product  p(pid, name, price, qty, cat, sup);
    inventory.addProduct(p);

    cout << "[OK] Product added with ID " << pid << ".\n";
}

void adminRemoveProduct() {
    cout << "\n-- Remove Product --\n";
    int id;
    cout << "Enter Product ID: "; cin >> id;
    if (inventory.removeProduct(id))
        cout << "[OK] Product " << id << " removed.\n";
    else
        cout << "[!] Product not found.\n";
}

void adminUpdateStock() {
    cout << "\n-- Update Stock --\n";
    int id, qty;
    cout << "Product ID   : "; cin >> id;
    cout << "New Quantity : "; cin >> qty;
    if (inventory.updateStock(id, qty))
        cout << "[OK] Stock updated.\n";
    else
        cout << "[!] Product not found.\n";
}

void adminViewOrders() {
    cout << "\n-- All Orders --\n";
    if (orders.empty()) { cout << "  No orders yet.\n"; return; }
    for (const auto& o : orders)
        o.displayOrder();
}

void adminUpdateOrderStatus() {
    cout << "\n-- Update Order Status --\n";
    int id; cout << "Order ID: "; cin >> id;
    for (auto& o : orders) {
        if (o.getOrderId() == id) {
            cout << "Current Status: " << o.getStatus() << "\n";
            cout << "New Status (Pending/Confirmed/Shipped/Delivered/Cancelled): ";
            string s; clearInput(); getline(cin, s);
            o.setStatus(s);
            cout << "[OK] Status updated.\n";
            return;
        }
    }
    cout << "[!] Order not found.\n";
}

void adminViewCustomers() {
    cout << "\n-- Registered Customers --\n";
    if (customers.empty()) { cout << "  No customers.\n"; return; }

    /* Polymorphism: User* pointer pointing to Customer objects */
    for (const auto& c : customers) {
        User* u = const_cast<Customer*>(&c);   // base pointer to derived object
        u->displayProfile();
    }
}

void adminMenu(Admin& admin) {
    int choice;
    do {
        printDivider();
        cout << " ADMIN MENU  |  Logged in as: " << admin.getName() << "\n";
        printDivider();
        cout << " 1. View Inventory\n";
        cout << " 2. Add Product\n";
        cout << " 3. Remove Product\n";
        cout << " 4. Update Stock\n";
        cout << " 5. View All Orders\n";
        cout << " 6. Update Order Status\n";
        cout << " 7. View All Customers\n";
        cout << " 8. Reports\n";
        cout << " 9. Save & Logout\n";
        printDivider();
        cout << " Choice: "; cin >> choice;

        switch (choice) {
            case 1:
                cout << "\n-- Current Inventory --\n";
                inventory.displayInventory();
                break;
            case 2: adminAddProduct();        break;
            case 3: adminRemoveProduct();     break;
            case 4: adminUpdateStock();       break;
            case 5: adminViewOrders();        break;
            case 6: adminUpdateOrderStatus(); break;
            case 7: adminViewCustomers();     break;
            case 8: {
                Report rpt;
                int rc;
                cout << "\n 1.Inventory  2.Sales  3.Transactions  4.Low Stock  5.All\n";
                cout << " Choice: "; cin >> rc;
                if (rc == 1) rpt.generateInventoryReport(inventory);
                else if (rc == 2) rpt.generateSalesReport(orders);
                else if (rc == 3) rpt.generateTransactionReport(transactions);
                else if (rc == 4) rpt.generateLowStockReport(inventory);
                else rpt.showReport(inventory, orders, transactions);
                break;
            }
            case 9:
                saveAllData();
                cout << " Goodbye, " << admin.getName() << "!\n";
                break;
            default:
                cout << "[!] Invalid choice.\n";
        }
    } while (choice != 9);
}

/* ==============================================================
 *  CUSTOMER MENU
 * ============================================================== */

void customerBrowseProducts() {
    cout << "\n-- Available Products --\n";
    inventory.displayInventory();
}

void customerPlaceOrder(Customer& cust) {
    if (inventory.getProductCount() == 0) {
        cout << "[!] No products available.\n";
        return;
    }

    cout << "\n-- Place Order --\n";
    inventory.displayInventory();

    Order order(nextOrderId, cust.getUserId(), cust.getName(), getCurrentDate());
    bool  addingItems = true;

    while (addingItems) {
        int pid, qty;
        cout << "\nEnter Product ID (0 to finish): "; cin >> pid;
        if (pid == 0) break;

        Product* p = inventory.searchProduct(pid);
        if (!p) { cout << "[!] Product not found.\n"; continue; }

        cout << "Quantity: "; cin >> qty;
        if (qty <= 0 || qty > p->getQuantity()) {
            cout << "[!] Invalid quantity (available: " << p->getQuantity() << ").\n";
            continue;
        }

        order.addItem(*p, qty);
        /* Reduce stock after adding to order */
        p->setQuantity(p->getQuantity() - qty);
        cout << "[OK] Added " << qty << "x " << p->getName() << " to cart.\n";
    }

    if (order.getItems().empty()) {
        cout << "[!] Order cancelled – no items added.\n";
        return;
    }

    order.setStatus("Confirmed");
    orders.push_back(order);

    /* Record transaction */
    Transaction txn(nextTransactionId, nextOrderId,
                    "Online Purchase", order.calculateTotal(), getCurrentDate());
    transactions.push_back(txn);

    /* Award 1 loyalty point per dollar spent */
    cust.addLoyaltyPoints((int)order.calculateTotal());

    cout << "\n[Order Confirmed]\n";
    orders.back().displayOrder();
    txn.displayTransaction();

    nextOrderId++;
    nextTransactionId++;
}

void customerViewOrders(const Customer& cust) {
    cout << "\n-- Your Orders --\n";
    bool found = false;
    for (const auto& o : orders) {
        if (o.getCustomerId() == cust.getUserId()) {
            o.displayOrder();
            found = true;
        }
    }
    if (!found) cout << "  You have no orders yet.\n";
}

void customerMenu(Customer& cust) {
    int choice;
    do {
        printDivider();
        cout << " CUSTOMER MENU  |  Welcome, " << cust.getName() << "\n";
        printDivider();
        cout << " 1. View My Profile\n";
        cout << " 2. Browse Products\n";
        cout << " 3. Place an Order\n";
        cout << " 4. View My Orders\n";
        cout << " 5. Save & Logout\n";
        printDivider();
        cout << " Choice: "; cin >> choice;

        switch (choice) {
            case 1: cust.displayProfile();          break;
            case 2: customerBrowseProducts();        break;
            case 3: customerPlaceOrder(cust);        break;
            case 4: customerViewOrders(cust);        break;
            case 5:
                saveAllData();
                cout << " Goodbye, " << cust.getName() << "!\n";
                break;
            default:
                cout << "[!] Invalid choice.\n";
        }
    } while (choice != 5);
}

/* ==============================================================
 *  REGISTRATION
 * ============================================================== */

void registerCustomer() {
    cout << "\n-- Register New Customer --\n";
    string name, email, password, address;
    clearInput();
    cout << "Full Name : "; getline(cin, name);
    cout << "Email     : "; getline(cin, email);
    cout << "Password  : "; getline(cin, password);
    cout << "Address   : "; getline(cin, address);

    /* Check email uniqueness */
    for (const auto& c : customers)
        if (c.getEmail() == email) { cout << "[!] Email already registered.\n"; return; }

    customers.push_back(Customer(nextCustomerId, name, email, password, address));
    cout << "[OK] Registered successfully! Your ID: " << nextCustomerId << "\n";
    nextCustomerId++;
}

/* ==============================================================
 *  LOGIN
 * ============================================================== */

/* Returns index into admins[] or customers[]. Negative = not found. */
int loginAdmin(const string& email, const string& password) {
    for (int i = 0; i < (int)admins.size(); i++)
        if (admins[i].authenticate(email, password))
            return i;
    return -1;
}

int loginCustomer(const string& email, const string& password) {
    for (int i = 0; i < (int)customers.size(); i++)
        if (customers[i].authenticate(email, password))
            return i;
    return -1;
}

/* ==============================================================
 *  MAIN
 * ============================================================== */

int main() {
    printDivider();
    cout << "   INVENTORY & ORDER MANAGEMENT SYSTEM\n";
    cout << "   OOP Final Project – Spring 2026\n";
    printDivider();

    loadAllData();

    int mainChoice;
    do {
        printDivider();
        cout << " MAIN MENU\n";
        printDivider();
        cout << " 1. Admin Login\n";
        cout << " 2. Customer Login\n";
        cout << " 3. Register as Customer\n";
        cout << " 4. Exit\n";
        printDivider();
        cout << " Choice: "; cin >> mainChoice;

        if (mainChoice == 1) {
            string email, password;
            clearInput();
            cout << "Email   : "; getline(cin, email);
            cout << "Password: "; getline(cin, password);

            int idx = loginAdmin(email, password);
            if (idx >= 0) {
                /* Polymorphism demo: User* pointing to Admin */
                User* u = &admins[idx];
                cout << "\n[Access Granted] ";
                u->displayProfile();        // calls Admin::displayProfile()
                adminMenu(admins[idx]);
            } else {
                cout << "[!] Invalid admin credentials.\n";
            }

        } else if (mainChoice == 2) {
            string email, password;
            clearInput();
            cout << "Email   : "; getline(cin, email);
            cout << "Password: "; getline(cin, password);

            int idx = loginCustomer(email, password);
            if (idx >= 0) {
                /* Polymorphism demo: User* pointing to Customer */
                User* u = &customers[idx];
                cout << "\n[Access Granted] ";
                u->displayProfile();        // calls Customer::displayProfile()
                customerMenu(customers[idx]);
            } else {
                cout << "[!] Invalid customer credentials.\n";
            }

        } else if (mainChoice == 3) {
            registerCustomer();

        } else if (mainChoice == 4) {
            saveAllData();
            cout << " Exiting system. Goodbye!\n";

        } else {
            cout << "[!] Invalid choice.\n";
        }

    } while (mainChoice != 4);

    return 0;
}
