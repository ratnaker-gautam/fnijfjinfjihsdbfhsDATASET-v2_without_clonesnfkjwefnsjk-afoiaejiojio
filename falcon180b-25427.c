//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_CUSTOMERS 100
#define MAX_TRANSACTIONS 1000

typedef struct {
    char name[100];
    int quantity;
    double price;
} Item;

typedef struct {
    char name[100];
    char address[200];
    int phone;
} Customer;

typedef struct {
    int customer_id;
    int item_id;
    int quantity;
    double total_price;
} Transaction;

Item items[MAX_ITEMS];
Customer customers[MAX_CUSTOMERS];
Transaction transactions[MAX_TRANSACTIONS];
int num_items = 0, num_customers = 0, num_transactions = 0;

void add_item(char* name, int quantity, double price) {
    strcpy(items[num_items].name, name);
    items[num_items].quantity = quantity;
    items[num_items].price = price;
    num_items++;
}

void add_customer(char* name, char* address, int phone) {
    strcpy(customers[num_customers].name, name);
    strcpy(customers[num_customers].address, address);
    customers[num_customers].phone = phone;
    num_customers++;
}

void add_transaction(int customer_id, int item_id, int quantity, double total_price) {
    transactions[num_transactions].customer_id = customer_id;
    transactions[num_transactions].item_id = item_id;
    transactions[num_transactions].quantity = quantity;
    transactions[num_transactions].total_price = total_price;
    num_transactions++;
}

void print_items() {
    printf("Items:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s - %d in stock - $%.2f each\n", items[i].name, items[i].quantity, items[i].price);
    }
}

void print_customers() {
    printf("Customers:\n");
    for (int i = 0; i < num_customers; i++) {
        printf("%s - %s - %d\n", customers[i].name, customers[i].address, customers[i].phone);
    }
}

void print_transactions() {
    printf("Transactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("Customer %d bought %d of item %d for a total of $%.2f\n", transactions[i].customer_id, transactions[i].quantity, transactions[i].item_id, transactions[i].total_price);
    }
}

int main() {
    // Add items
    add_item("Aspirin", 100, 5.99);
    add_item("Band-Aids", 50, 3.49);
    add_item("Cough Syrup", 25, 8.99);

    // Add customers
    add_customer("John Doe", "123 Main St.", 5551234);
    add_customer("Jane Smith", "456 Maple Ave.", 5555678);

    // Add transactions
    add_transaction(0, 0, 2, 11.98);
    add_transaction(1, 1, 1, 3.49);
    add_transaction(0, 2, 1, 8.99);

    print_items();
    print_customers();
    print_transactions();

    return 0;
}