//Code Llama-13B DATASET v1.0 Category: Medical Store Management System ; Style: multivariable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Structure for storing customer information
struct customer {
    char name[50];
    char address[50];
    char phone[20];
};

// Structure for storing inventory information
struct inventory {
    char name[50];
    int quantity;
    float price;
};

// Structure for storing transaction information
struct transaction {
    char customer_name[50];
    char item_name[50];
    int quantity;
    float price;
    char date[20];
};

// Function to add a customer to the database
void add_customer(struct customer customer) {
    FILE *fp;
    fp = fopen("customers.txt", "a");
    fprintf(fp, "%s\n%s\n%s\n", customer.name, customer.address, customer.phone);
    fclose(fp);
}

// Function to add an item to the inventory
void add_item(struct inventory inventory) {
    FILE *fp;
    fp = fopen("inventory.txt", "a");
    fprintf(fp, "%s\n%d\n%f\n", inventory.name, inventory.quantity, inventory.price);
    fclose(fp);
}

// Function to perform a transaction
void perform_transaction(struct transaction transaction) {
    FILE *fp;
    fp = fopen("transactions.txt", "a");
    fprintf(fp, "%s\n%s\n%d\n%f\n%s\n", transaction.customer_name, transaction.item_name, transaction.quantity, transaction.price, transaction.date);
    fclose(fp);
}

int main() {
    struct customer customer;
    struct inventory inventory;
    struct transaction transaction;

    // Add a customer
    strcpy(customer.name, "John Doe");
    strcpy(customer.address, "123 Main St");
    strcpy(customer.phone, "555-555-5555");
    add_customer(customer);

    // Add an item to the inventory
    strcpy(inventory.name, "Apple");
    inventory.quantity = 10;
    inventory.price = 5.99;
    add_item(inventory);

    // Perform a transaction
    strcpy(transaction.customer_name, "John Doe");
    strcpy(transaction.item_name, "Apple");
    transaction.quantity = 5;
    transaction.price = 5.99;
    strcpy(transaction.date, "01/01/2023");
    perform_transaction(transaction);

    return 0;
}