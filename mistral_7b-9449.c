//MISTRAL-7B DATASET v1.0 Category: Cafe Billing System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * This is a simple C Cafe Billing System.
 * I'm Linus Torvalds and I don't write pretty code.
 * But I do write code that works.
 *
 * This program allows you to add items to a bill and calculate the total cost.
 * It's not efficient, it's not elegant, but it gets the job done.
 */

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    float price;
} item_t;

item_t items[MAX_ITEMS];
int num_items = 0;
float total_cost = 0.0;

void add_item(const char *name, float price) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Max number of items reached.\n");
        return;
    }

    strcpy(items[num_items].name, name);
    items[num_items].price = price;
    num_items++;
}

void print_bill() {
    printf("\n---- CAFE BILLING SYSTEM ----\n");
    printf("Item\t\tName\t\tPrice\tCost\n");

    for (int i = 0; i < num_items; i++) {
        printf("%d\t%s\t%.2f\t%.2f\n", i + 1, items[i].name, items[i].price, items[i].price);
        total_cost += items[i].price;
    }

    printf("\nTotal Cost:\t%.2f\n", total_cost);
}

int main() {
    const char *item_names[] = {
        "Cappuccino",
        "Latte",
        "Americano",
        "Espresso",
        "Mocha",
        "Tea"
    };

    float item_prices[] = {
        3.50,
        3.75,
        2.50,
        2.00,
        3.25,
        2.00
    };

    for (int i = 0; i < 6; i++) {
        add_item(item_names[i], item_prices[i]);
    }

    print_bill();

    return 0;
}