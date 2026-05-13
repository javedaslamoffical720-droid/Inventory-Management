#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include "Inventory.h"
#include "Order.h"
#include "Transaction.h"
#include "Customer.h"
#include "Admin.h"
using namespace std;

/*
 * FileHandler: Handles all file I/O for the system.
 * Saves and loads Inventory, Orders, Transactions, and Users to/from .dat files.
 * Uses '|' as a field delimiter and a block format for Orders (multi-item).
 *
 * File formats:
 *   products.dat     -> pid|name|price|qty|catId|catName|supId|supName|supContact
 *   customers.dat    -> uid|name|email|password|address
 *   admins.dat       -> uid|name|email|password|department
 *   orders.dat       -> ORDER|oid|custId|custName|date|status  (one per block)
 *                       ITEM|pid|pname|price|qty              (one per item)
 *                       ENDORDER
 *   transactions.dat -> txnId|orderId|type|amount|date
 */
class FileHandler {
public:
    static const string PRODUCTS_FILE;
    static const string CUSTOMERS_FILE;
    static const string ADMINS_FILE;
    static const string ORDERS_FILE;
    static const string TRANSACTIONS_FILE;

    /* Inventory */
    static void saveInventory(const Inventory& inv);
    static bool loadInventory(Inventory& inv);

    /* Users */
    static void saveCustomers(const vector<Customer>& customers);
    static bool loadCustomers(vector<Customer>& customers);

    static void saveAdmins(const vector<Admin>& admins);
    static bool loadAdmins(vector<Admin>& admins);

    /* Orders */
    static void saveOrders(const vector<Order>& orders);
    static bool loadOrders(vector<Order>& orders);

    /* Transactions */
    static void saveTransactions(const vector<Transaction>& transactions);
    static bool loadTransactions(vector<Transaction>& transactions);

    /* Save everything in one call */
    static void saveAll(const Inventory& inv,
                        const vector<Customer>& customers,
                        const vector<Admin>& admins,
                        const vector<Order>& orders,
                        const vector<Transaction>& transactions);
};

#endif
