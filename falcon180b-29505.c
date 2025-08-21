//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct {
    char name[50];
    double amount;
    char category[50];
} item;

void add_item(item items[], int size, char name[], double amount, char category[]) {
    if (size >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }

    strcpy(items[size].name, name);
    items[size].amount = amount;
    strcpy(items[size].category, category);

    size++;
}

void display_items(item items[], int size) {
    printf("Item Name\tAmount\tCategory\n");

    for (int i = 0; i < size; i++) {
        printf("%s\t\t%.2f\t\t%s\n", items[i].name, items[i].amount, items[i].category);
    }
}

int main() {
    item items[MAX_ITEMS];
    int size = 0;

    add_item(items, size, "Rent", 1000.00, "Housing");
    add_item(items, size, "Electricity", 150.00, "Utilities");
    add_item(items, size, "Water", 75.00, "Utilities");
    add_item(items, size, "Internet", 50.00, "Utilities");
    add_item(items, size, "Groceries", 200.00, "Food");
    add_item(items, size, "Dining Out", 75.00, "Food");
    add_item(items, size, "Entertainment", 50.00, "Leisure");
    add_item(items, size, "Gym Membership", 30.00, "Leisure");

    display_items(items, size);

    return 0;
}