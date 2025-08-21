//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_CUSTOMERS 50
#define MAX_TRANSACTIONS 500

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
    char customer_name[50];
} Transaction;

Item items[MAX_ITEMS];
Customer customers[MAX_CUSTOMERS];
Transaction transactions[MAX_TRANSACTIONS];

int num_items = 0, num_customers = 0, num_transactions = 0;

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

void add_transaction(int item_id, int quantity, float total_price, char* customer_name) {
    strcpy(transactions[num_transactions].customer_name, customer_name);
    transactions[num_transactions].item_id = item_id;
    transactions[num_transactions].quantity = quantity;
    transactions[num_transactions].total_price = total_price;
    num_transactions++;
}

void print_items() {
    printf("ITEMS:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s - %d in stock - $%.2f each\n", items[i].name, items[i].quantity, items[i].price);
    }
}

void print_customers() {
    printf("CUSTOMERS:\n");
    for (int i = 0; i < num_customers; i++) {
        printf("%s (ID: %d)\n", customers[i].name, customers[i].customer_id);
    }
}

void print_transactions() {
    printf("TRANSACTIONS:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("%s bought %d %s(s) for a total of $%.2f\n", transactions[i].customer_name, transactions[i].quantity, items[transactions[i].item_id].name, transactions[i].total_price);
    }
}

int main() {
    add_item("Aspirin", 100, 0.50);
    add_item("Bandages", 50, 1.25);
    add_item("Gauze", 25, 2.00);

    add_customer("Sherlock Holmes", 1);
    add_customer("Dr. Watson", 2);

    add_transaction(0, 10, 5.00, "Sherlock Holmes");
    add_transaction(1, 5, 6.25, "Dr. Watson");

    print_items();
    print_customers();
    print_transactions();

    return 0;
}