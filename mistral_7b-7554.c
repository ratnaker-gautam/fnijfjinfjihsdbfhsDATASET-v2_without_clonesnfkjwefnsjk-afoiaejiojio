//MISTRAL-7B DATASET v1.0 Category: Cafe Billing System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ITEMS 10
#define MAX_NAME_LEN 20
#define MAX_PRICE 100

typedef struct {
    char name[MAX_NAME_LEN];
    int quantity;
    float price;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int num_items;
    float total;
} Bill;

void generate_random_item(Item *item) {
    char names[][MAX_NAME_LEN] = {
        "Squid-ink Spaghetti",
        "Melting Clock Sandwich",
        "Bewitched Broccoli",
        "Choco-Lava Mug Cake",
        "Dreamy Donut",
        "Moonlit Mocha",
        "Quantum Quiche",
        "Peculiar Pancakes",
        "Surreal Soup",
        "Time-Travel Tea"
    };

    int i = rand() % 10;
    strcpy(item->name, names[i]);
    item->quantity = rand() % 5 + 1;
    item->price = (float) rand() / RAND_MAX * MAX_PRICE;
}

void add_item_to_bill(Bill *bill, Item item) {
    bill->items[bill->num_items] = item;
    bill->num_items++;
    bill->total += item.price * item.quantity;
}

int main() {
    srand(time(NULL));

    Bill bill;
    bill.num_items = 0;

    printf("Welcome to the Cafe of the Absurd!\n");

    for (int i = 0; i < 5; i++) {
        Item item;
        generate_random_item(&item);
        printf("You have ordered %s. This will cost you %g. You have ordered %d of this item.\n", item.name, item.price, item.quantity);
        add_item_to_bill(&bill, item);
    }

    printf("\nYour bill:\n");
    for (int i = 0; i < bill.num_items; i++) {
        printf("%s x %d = %g\n", bill.items[i].name, bill.items[i].quantity, bill.items[i].price * bill.items[i].quantity);
    }

    printf("\nTotal: %g\n", bill.total);

    return 0;
}