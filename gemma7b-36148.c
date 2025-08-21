//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <time.h>

#define MAX_ITEM_NUM 100
#define MAX_CUST_NUM 50

typedef struct Item {
    char name[50];
    int quantity;
    float price;
} Item;

typedef struct Customer {
    char name[50];
    char address[100];
    int phone_num;
    int customer_id;
} Customer;

Item items[MAX_ITEM_NUM];
Customer customers[MAX_CUST_NUM];

void addItem(Item item) {
    int i = 0;
    for (; i < MAX_ITEM_NUM && items[i].name[0] != '\0'; i++) {}
    items[i] = item;
}

void addCustomer(Customer customer) {
    int i = 0;
    for (; i < MAX_CUST_NUM && customers[i].name[0] != '\0'; i++) {}
    customers[i] = customer;
}

int main() {
    // Create a new item
    Item item1 = {"Apple", 10, 1.20};
    addItem(item1);

    // Create a new customer
    Customer customer1 = {"John Doe", "123 Main St.", 555123, 1};
    addCustomer(customer1);

    // Print the item name
    printf("Item name: %s\n", items[0].name);

    // Print the customer name
    printf("Customer name: %s\n", customers[0].name);

    return 0;
}