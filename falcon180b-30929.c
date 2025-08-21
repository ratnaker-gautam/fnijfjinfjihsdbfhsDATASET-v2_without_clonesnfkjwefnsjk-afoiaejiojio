//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define MAX_DESCRIPTION_LEN 100
#define MAX_CATEGORY_LEN 50
#define MAX_PAYMENT_AMOUNT 1000

typedef struct {
    char name[MAX_NAME_LEN];
    char description[MAX_DESCRIPTION_LEN];
    char category[MAX_CATEGORY_LEN];
    int payment_amount;
} Item;

void add_item(Item* items, int num_items, char* name, char* description, char* category, int payment_amount) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }

    int i;
    for (i = 0; i < num_items; i++) {
        if (strcmp(items[i].name, name) == 0) {
            printf("Error: Duplicate item name.\n");
            return;
        }
    }

    strcpy(items[num_items].name, name);
    strcpy(items[num_items].description, description);
    strcpy(items[num_items].category, category);
    items[num_items].payment_amount = payment_amount;

    num_items++;
}

void delete_item(Item* items, int num_items, char* name) {
    int i;
    for (i = 0; i < num_items; i++) {
        if (strcmp(items[i].name, name) == 0) {
            memmove(&items[i], &items[i+1], (num_items - i - 1) * sizeof(Item));
            num_items--;
            return;
        }
    }

    printf("Error: Item not found.\n");
}

void display_items(Item* items, int num_items) {
    printf("Item\tDescription\tCategory\tPayment Amount\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s\t%s\t%s\t$%d\n", items[i].name, items[i].description, items[i].category, items[i].payment_amount);
    }
}

void main() {
    Item items[MAX_ITEMS];
    int num_items = 0;

    add_item(items, num_items, "Groceries", "Food and household items", "Expenses", 500);
    add_item(items, num_items, "Rent", "Monthly rent payment", "Expenses", 1000);
    add_item(items, num_items, "Salary", "Monthly income", "Income", 4000);

    display_items(items, num_items);

    delete_item(items, num_items, "Groceries");

    display_items(items, num_items);
}