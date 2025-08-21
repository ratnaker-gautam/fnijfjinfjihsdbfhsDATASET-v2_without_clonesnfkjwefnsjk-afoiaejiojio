//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 1000
#define MAX_CUSTOMERS 1000

typedef struct {
    char name[50];
    int quantity;
    float price;
} Item;

typedef struct {
    char name[50];
    int customer_id;
    char address[100];
    char phone_number[15];
} Customer;

Item items[MAX_ITEMS];
Customer customers[MAX_CUSTOMERS];

int num_items = 0;
int num_customers = 0;

void add_item(Item item) {
    items[num_items] = item;
    num_items++;
}

void display_items() {
    printf("Items:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s - %d units - $%.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

void add_customer(Customer customer) {
    customers[num_customers] = customer;
    num_customers++;
}

void display_customers() {
    printf("Customers:\n");
    for (int i = 0; i < num_customers; i++) {
        printf("%s - Customer ID: %d - Address: %s - Phone Number: %s\n", customers[i].name, customers[i].customer_id, customers[i].address, customers[i].phone_number);
    }
}

int main() {
    add_item((Item) {"Aspirin", 100, 5.99});
    add_item((Item) {"Ibuprofen", 50, 7.99});
    add_item((Item) {"Tylenol", 75, 9.99});

    add_customer((Customer) {"John Doe", 1, "123 Main St.", "555-1234"});
    add_customer((Customer) {"Jane Smith", 2, "456 Oak Ave.", "555-5678"});

    display_items();
    display_customers();

    return 0;
}