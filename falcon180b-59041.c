//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ITEMS 50
#define MAX_CUSTOMERS 100
#define MAX_ORDERS 100

typedef struct item {
    char name[50];
    float price;
} Item;

typedef struct customer {
    char name[50];
    int age;
    float balance;
} Customer;

typedef struct order {
    int order_id;
    Customer customer;
    Item item;
    float quantity;
    float total_price;
} Order;

void generate_random_string(char* str, int length) {
    for (int i = 0; i < length; i++) {
        str[i] = 'a' + rand() % 26;
    }
    str[length] = '\0';
}

int main() {
    srand(time(NULL));

    Item items[MAX_ITEMS];
    Customer customers[MAX_CUSTOMERS];
    Order orders[MAX_ORDERS];

    int num_items = 0;
    int num_customers = 0;
    int num_orders = 0;

    for (int i = 0; i < MAX_ITEMS; i++) {
        generate_random_string(items[i].name, 10);
        items[i].price = rand() % 100;
        num_items++;
    }

    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        generate_random_string(customers[i].name, 20);
        customers[i].age = rand() % 100;
        customers[i].balance = rand() % 1000;
        num_customers++;
    }

    for (int i = 0; i < MAX_ORDERS; i++) {
        orders[i].order_id = i + 1;
        orders[i].customer = customers[rand() % num_customers];
        orders[i].item = items[rand() % num_items];
        orders[i].quantity = rand() % 10;
        orders[i].total_price = orders[i].item.price * orders[i].quantity;
        num_orders++;
    }

    printf("Number of items: %d\n", num_items);
    printf("Number of customers: %d\n", num_customers);
    printf("Number of orders: %d\n", num_orders);

    return 0;
}