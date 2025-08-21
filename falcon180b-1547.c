//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 1000
#define MAX_CUSTOMERS 1000
#define MAX_TRANSACTIONS 1000

typedef struct {
    char name[50];
    int quantity;
    float price;
} Item;

typedef struct {
    char name[50];
    int customer_id;
} Customer;

typedef struct {
    int item_id;
    int quantity;
    float total_price;
} Transaction;

Item items[MAX_ITEMS];
Customer customers[MAX_CUSTOMERS];
Transaction transactions[MAX_TRANSACTIONS];

int num_items = 0;
int num_customers = 0;
int num_transactions = 0;

void add_item(char* name, int quantity, float price) {
    strcpy(items[num_items].name, name);
    items[num_items].quantity = quantity;
    items[num_items].price = price;
    num_items++;
}

void add_customer(char* name, int customer_id) {
    strcpy(customers[num_customers].name, name);
    customers[num_customers].customer_id = customer_id;
    num_customers++;
}

void add_transaction(int item_id, int quantity, float total_price) {
    transactions[num_transactions].item_id = item_id;
    transactions[num_transactions].quantity = quantity;
    transactions[num_transactions].total_price = total_price;
    num_transactions++;
}

void print_items() {
    printf("Items:\n");
    for(int i=0; i<num_items; i++) {
        printf("%s - %d units - $%.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

void print_customers() {
    printf("Customers:\n");
    for(int i=0; i<num_customers; i++) {
        printf("%s - Customer ID: %d\n", customers[i].name, customers[i].customer_id);
    }
}

void print_transactions() {
    printf("Transactions:\n");
    for(int i=0; i<num_transactions; i++) {
        printf("Item ID: %d - Quantity: %d - Total Price: $%.2f\n", transactions[i].item_id, transactions[i].quantity, transactions[i].total_price);
    }
}

int main() {
    add_item("Aspirin", 100, 0.25);
    add_item("Band-Aids", 50, 0.10);
    add_item("Cough Drops", 200, 0.05);

    add_customer("John Doe", 1);
    add_customer("Jane Smith", 2);

    add_transaction(0, 10, 2.50);
    add_transaction(1, 20, 1.00);
    add_transaction(2, 50, 2.50);

    print_items();
    print_customers();
    print_transactions();

    return 0;
}