//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CATEGORIES 10
#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define MAX_AMOUNT_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    int id;
} category;

typedef struct {
    char name[MAX_NAME_LEN];
    int category_id;
    double amount;
} item;

int num_categories = 0;
category categories[MAX_CATEGORIES];

int num_items = 0;
item items[MAX_ITEMS];

void add_category(char *name) {
    if (num_categories >= MAX_CATEGORIES) {
        printf("Error: Maximum number of categories reached.\n");
        return;
    }

    strcpy(categories[num_categories].name, name);
    categories[num_categories].id = num_categories + 1;
    num_categories++;
}

int get_category_id(char *name) {
    for (int i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, name) == 0) {
            return categories[i].id;
        }
    }

    return -1;
}

void add_item(char *category_name, char *name, double amount) {
    int category_id = get_category_id(category_name);

    if (category_id == -1) {
        printf("Error: Category not found.\n");
        return;
    }

    if (num_items >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }

    strcpy(items[num_items].name, name);
    items[num_items].category_id = category_id;
    items[num_items].amount = amount;
    num_items++;
}

void print_items() {
    for (int i = 0; i < num_items; i++) {
        printf("%d. %s ($%.2f) - %s\n", i + 1, items[i].name, items[i].amount, categories[items[i].category_id - 1].name);
    }
}

int main() {
    add_category("Food");
    add_category("Transportation");
    add_category("Entertainment");

    add_item("Food", "Groceries", 100.00);
    add_item("Transportation", "Gas", 50.00);
    add_item("Entertainment", "Movies", 25.00);

    print_items();

    return 0;
}