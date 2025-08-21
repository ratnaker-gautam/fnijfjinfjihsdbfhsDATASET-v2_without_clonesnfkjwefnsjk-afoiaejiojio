//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_ITEM_NAME_LEN 50

typedef struct {
    char name[MAX_ITEM_NAME_LEN];
    int quantity;
    float price;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int num_items;
    float total_price;
} Bill;

void add_item(Bill *bill, Item *item) {
    if (bill->num_items < MAX_ITEMS) {
        bill->items[bill->num_items++] = *item;
    } else {
        printf("Error: Cannot add more items to bill.\n");
    }
}

void print_bill(Bill *bill) {
    printf("Cafe Billing System\n");
    printf("===================\n");
    for (int i = 0; i < bill->num_items; i++) {
        printf("%s\t%d\t%0.2f\n", bill->items[i].name, bill->items[i].quantity, bill->items[i].price);
    }
    printf("===================\n");
    printf("Total Price: %0.2f\n", bill->total_price);
}

int main() {
    Bill bill;
    bill.num_items = 0;
    bill.total_price = 0.0;

    Item item;
    strcpy(item.name, "Coffee");
    item.quantity = 1;
    item.price = 2.50;
    add_item(&bill, &item);

    strcpy(item.name, "Tea");
    item.quantity = 2;
    item.price = 2.00;
    add_item(&bill, &item);

    strcpy(item.name, "Cake");
    item.quantity = 1;
    item.price = 4.50;
    add_item(&bill, &item);

    print_bill(&bill);

    return 0;
}