//Falcon2-11B DATASET v1.0 Category: Medical Store Management System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int item_id;
    char item_name[50];
    float price;
    int quantity;
} item;

typedef struct {
    int customer_id;
    char customer_name[50];
    float balance;
} customer;

int main() {
    // Declare and initialize arrays to store items and customers
    item items[10];
    customer customers[10];

    // Populate the arrays with sample data
    items[0].item_id = 1;
    strcpy(items[0].item_name, "Band-Aid");
    items[0].price = 3.99;
    items[0].quantity = 10;

    items[1].item_id = 2;
    strcpy(items[1].item_name, "Tylenol");
    items[1].price = 4.99;
    items[1].quantity = 5;

    //... continue with the rest of the items

    customers[0].customer_id = 1;
    strcpy(customers[0].customer_name, "John Doe");
    customers[0].balance = 100.00;

    customers[1].customer_id = 2;
    strcpy(customers[1].customer_name, "Jane Smith");
    customers[1].balance = 50.00;

    //... continue with the rest of the customers

    // Display the items and customers
    printf("Items:\n");
    for (int i = 0; i < 10; i++) {
        printf("ID: %d, Name: %s, Price: $%.2f, Quantity: %d\n",
               items[i].item_id, items[i].item_name, items[i].price, items[i].quantity);
    }

    printf("\nCustomers:\n");
    for (int i = 0; i < 10; i++) {
        printf("ID: %d, Name: %s, Balance: $%.2f\n",
               customers[i].customer_id, customers[i].customer_name, customers[i].balance);
    }

    return 0;
}