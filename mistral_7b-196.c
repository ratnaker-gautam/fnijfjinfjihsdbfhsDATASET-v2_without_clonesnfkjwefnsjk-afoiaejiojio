//MISTRAL-7B DATASET v1.0 Category: Cafe Billing System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEMS 10
#define MAX_NAME_LEN 30
#define MAX_QUANTITY 10

typedef struct {
    char name[MAX_NAME_LEN];
    int price;
    int quantity;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int num_items;
    float total;
} Bill;

void init_bill(Bill *bill) {
    bill->num_items = 0;
    bill->total = 0.0;
}

void add_item(Bill *bill, const char *name, int price, int quantity) {
    if (bill->num_items >= MAX_ITEMS) {
        printf("Cannot add item: Maximum items reached.\n");
        return;
    }

    strcpy(bill->items[bill->num_items].name, name);
    bill->items[bill->num_items].price = price;
    bill->items[bill->num_items].quantity = quantity;

    bill->total += (float) price * quantity;
    bill->num_items++;
}

void print_bill(const Bill *bill) {
    printf("\n----------------------------------------\n");
    printf("| Item            | Price  | Quantity | Total |\n");
    printf("----------------------------------------\n");

    for (int i = 0; i < bill->num_items; i++) {
        printf("| %-15s | %-7d | %-10d | %-8.2f |\n", bill->items[i].name, bill->items[i].price, bill->items[i].quantity, (float) bill->items[i].price * bill->items[i].quantity);
    }

    printf("----------------------------------------\n");
    printf("| Total            |           |         | %-8.2f |\n", bill->total);
    printf("----------------------------------------\n");
}

int main() {
    Bill bill;
    init_bill(&bill);

    add_item(&bill, "Cappuccino", 3.5, 2);
    add_item(&bill, "Latte", 4.0, 3);
    add_item(&bill, "Espresso", 2.5, 4);

    print_bill(&bill);

    return 0;
}