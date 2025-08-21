//MISTRAL-7B DATASET v1.0 Category: Cafe Billing System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_ITEMS 50
#define MAX_NAME_LEN 50
#define TABLE_PRICE 5.0

typedef struct {
    char name[MAX_NAME_LEN];
    int qty;
    float price;
} Item;

bool is_full(Item items[MAX_ITEMS]) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].qty == 0) {
            return false;
        }
    }
    return true;
}

void add_item(Item *items, char *name, int qty, float price) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].qty == 0) {
            strcpy(items[i].name, name);
            items[i].qty = qty;
            items[i].price = price;
            break;
        }
    }
}

void remove_item(Item *items, char *name) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].qty = 0;
            break;
        }
    }
}

void print_bill(Item items[MAX_ITEMS]) {
    printf("\n-------- CAFETERIA BILL --------\n");
    float total = 0;
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].qty > 0) {
            printf("%-20s %3d x %6.2f = %8.2f\n", items[i].name, items[i].qty, items[i].price, items[i].qty * items[i].price);
            total += items[i].qty * items[i].price;
        }
    }
    printf("-------- SUBTOTAL --------\n");
    printf("%-20s %8.2f\n", "Subtotal", total);
    printf("-------- TABLE CHARGE --------\n");
    printf("%-20s %8.2f\n", "Table Charge", TABLE_PRICE);
    printf("-------- TOTAL --------\n");
    printf("%-20s %8.2f\n", "Total", total + TABLE_PRICE);
}

int main() {
    Item items[MAX_ITEMS];

    add_item(items, "Cappuccino", 3, 3.5);
    add_item(items, "Sandwich", 2, 5.0);
    add_item(items, "Muffin", 4, 2.5);

    if (is_full(items)) {
        printf("Cannot add more items.\n");
    } else {
        add_item(items, "Tea", 1, 1.5);
    }

    print_bill(items);

    remove_item(items, "Sandwich");
    print_bill(items);

    return 0;
}