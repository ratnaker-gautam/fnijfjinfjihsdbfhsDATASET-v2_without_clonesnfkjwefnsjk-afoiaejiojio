//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 10
#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    double amount;
    int category;
} item_t;

typedef struct {
    char name[MAX_NAME_LENGTH];
    double balance;
} category_t;

category_t categories[MAX_CATEGORIES];
item_t items[MAX_ITEMS];
int num_categories;
int num_items;

void add_category(char *name) {
    if (num_categories >= MAX_CATEGORIES) {
        printf("Error: Too many categories.\n");
        return;
    }
    strcpy(categories[num_categories].name, name);
    categories[num_categories].balance = 0.0;
    num_categories++;
}

int get_category_index(char *name) {
    for (int i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void add_item(char *name, double amount, int category) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Too many items.\n");
        return;
    }
    strcpy(items[num_items].name, name);
    items[num_items].amount = amount;
    items[num_items].category = category;
    num_items++;
}

void print_items(int category_index) {
    printf("Items in category %s:\n", categories[category_index].name);
    for (int i = 0; i < num_items; i++) {
        if (items[i].category == category_index) {
            printf("%s: $%.2f\n", items[i].name, items[i].amount);
        }
    }
}

void print_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s: $%.2f\n", categories[i].name, categories[i].balance);
    }
}

int main() {
    add_category("Groceries");
    add_category("Entertainment");
    add_category("Clothing");
    add_item("Milk", 3.99, 0);
    add_item("Bread", 2.50, 0);
    add_item("Movie Ticket", 10.00, 1);
    add_item("Shirt", 20.00, 2);
    print_categories();
    print_items(0);
    print_items(1);
    print_items(2);
    return 0;
}