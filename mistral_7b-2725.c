//MISTRAL-7B DATASET v1.0 Category: Cafe Billing System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_ITEMS 10
#define MAX_NAME_LEN 30
#define MAX_ITEM_NAME_LEN 20
#define MAX_PRICE 100.0

typedef struct {
    char name[MAX_NAME_LEN];
    char item_name[MAX_ITEM_NAME_LEN];
    float price;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int num_items;
} Order;

typedef struct {
    char name[MAX_NAME_LEN];
    Order orders[10];
    int num_orders;
} Customer;

void generate_random_item(Item* item) {
    const char* items[] = {"Bubblegum", "Chocolate-covered grasshoppers", "Melting watch", "Tea made of dreams", "Moonbeam pasta"};
    int random_index = rand() % (sizeof(items) / sizeof(items[0]));
    strcpy(item->item_name, items[random_index]);
    item->price = (float) rand() / RAND_MAX * MAX_PRICE;
}

void add_item_to_order(Order* order, Item item) {
    order->items[order->num_items] = item;
    order->num_items++;
}

void print_order(Order order) {
    printf("\nOrder for %s:\n", order.items[0].name);
    for (int i = 0; i < order.num_items; i++) {
        printf("%s: %.2f\n", order.items[i].item_name, order.items[i].price);
    }
    printf("Total: %.2f\n", order.num_items * order.items[0].price);
}

void add_order_to_customer(Customer* customer, Order order) {
    customer->orders[customer->num_orders] = order;
    customer->num_orders++;
}

int main() {
    srand(time(NULL));

    Customer customer;
    strcpy(customer.name, "Alice in Wonderland");

    while (1) {
        Item item;
        generate_random_item(&item);

        Order order;
        strcpy(order.items[0].name, customer.name);
        add_item_to_order(&order, item);
        add_order_to_customer(&customer, order);

        if (customer.num_orders >= 3) {
            printf("\n%s's Bill:\n", customer.name);
            for (int i = 0; i < customer.num_orders; i++) {
                print_order(customer.orders[i]);
            }
            printf("Total bill: %.2f\n", customer.num_orders * customer.orders[0].items[0].price);
            break;
        }

        usleep(rand() % 500000 + 100000);
    }

    return 0;
}