//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_CUSTOMERS 50
#define MAX_ORDERS 100

typedef struct {
    char name[50];
    int order_count;
    float total_spent;
} Customer;

typedef struct {
    char name[50];
    float price;
} Item;

typedef struct {
    int item_count;
    Item items[MAX_ITEMS];
} Order;

typedef struct {
    char name[50];
    Customer customers[MAX_CUSTOMERS];
} Cafe;

void initialize_cafe(Cafe* cafe) {
    int i;
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        strcpy(cafe->customers[i].name, "");
        cafe->customers[i].order_count = 0;
        cafe->customers[i].total_spent = 0.0;
    }
}

void add_item(Item* item, char* name, float price) {
    strcpy(item->name, name);
    item->price = price;
}

void add_order(Order* order, int item_count, Item items[MAX_ITEMS]) {
    int i;
    order->item_count = item_count;
    for (i = 0; i < item_count; i++) {
        strcpy(order->items[i].name, items[i].name);
        order->items[i].price = items[i].price;
    }
}

void place_order(Cafe* cafe, Customer* customer, Order* order) {
    customer->order_count++;
    customer->total_spent += order->items[0].price * order->item_count;
}

void print_customer_info(Customer* customer) {
    printf("Name: %s\n", customer->name);
    printf("Number of orders: %d\n", customer->order_count);
    printf("Total spent: $%.2f\n", customer->total_spent);
}

int main() {
    Cafe cafe;
    initialize_cafe(&cafe);

    Item items[MAX_ITEMS];
    add_item(&items[0], "Coffee", 2.50);
    add_item(&items[1], "Tea", 1.75);
    add_item(&items[2], "Pastry", 3.00);

    Customer customer1;
    strcpy(customer1.name, "John");
    place_order(&cafe, &customer1, &(Order){2, {items[0], items[2]}});

    Customer customer2;
    strcpy(customer2.name, "Jane");
    place_order(&cafe, &customer2, &(Order){1, {items[1]}});

    print_customer_info(&customer1);
    print_customer_info(&customer2);

    return 0;
}