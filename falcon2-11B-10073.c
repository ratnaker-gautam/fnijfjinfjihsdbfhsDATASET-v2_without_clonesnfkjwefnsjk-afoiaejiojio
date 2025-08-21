//Falcon2-11B DATASET v1.0 Category: Medical Store Management System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

// Declare a structure for a customer
struct Customer {
    int id;
    char name[50];
    char phone[15];
    char email[50];
};

// Declare a structure for a medicine
struct Medicine {
    int id;
    char name[50];
    char description[100];
    float price;
};

// Declare a structure for a transaction
struct Transaction {
    int id;
    struct Customer customer;
    struct Medicine medicine;
    float quantity;
    float price;
};

// Declare a structure for the store
struct Store {
    int id;
    char name[50];
    struct Medicine medicines[10];
    float profit;
};

int main() {
    // Create a store
    struct Store store;
    strcpy(store.name, "ABC Medical Store");
    float profit = 100000.00;
    store.id = 1;

    // Create a customer
    struct Customer customer;
    strcpy(customer.name, "John Doe");
    strcpy(customer.phone, "1234567890");
    strcpy(customer.email, "johndoe@example.com");
    customer.id = 1;

    // Create a medicine
    struct Medicine medicine;
    strcpy(medicine.name, "Panadol");
    strcpy(medicine.description, "Pain reliever");
    medicine.price = 5.99;
    medicine.id = 1;

    // Create a transaction
    struct Transaction transaction;
    transaction.id = 1;
    transaction.customer = customer;
    transaction.medicine = medicine;
    transaction.quantity = 10;
    transaction.price = 5.99;

    // Print the store details
    printf("Store name: %s\n", store.name);
    printf("Store ID: %d\n", store.id);
    printf("Store profit: $%.2f\n", profit);

    // Print the customer details
    printf("Customer name: %s\n", customer.name);
    printf("Customer phone: %s\n", customer.phone);
    printf("Customer email: %s\n", customer.email);
    printf("Customer ID: %d\n", customer.id);

    // Print the medicine details
    printf("Medicine name: %s\n", medicine.name);
    printf("Medicine description: %s\n", medicine.description);
    printf("Medicine price: $%.2f\n", medicine.price);
    printf("Medicine ID: %d\n", medicine.id);

    // Print the transaction details
    printf("Transaction ID: %d\n", transaction.id);
    printf("Customer name: %s\n", customer.name);
    printf("Medicine name: %s\n", medicine.name);
    printf("Quantity: %d\n", transaction.quantity);
    printf("Price: $%.2f\n", transaction.price);

    return 0;
}