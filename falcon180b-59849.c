//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CATEGORIES 10
#define MAX_ITEMS 100
#define MAX_LENGTH 100

typedef struct {
    char name[MAX_LENGTH];
    char description[MAX_LENGTH];
    float amount;
} item_t;

typedef struct {
    char name[MAX_LENGTH];
    item_t items[MAX_ITEMS];
    int num_items;
} category_t;

category_t categories[MAX_CATEGORIES];
int num_categories;

void add_category(char *name) {
    if (num_categories >= MAX_CATEGORIES) {
        printf("Error: Too many categories.\n");
        return;
    }
    strcpy(categories[num_categories].name, name);
    num_categories++;
}

void add_item(int category_index, char *name, char *description, float amount) {
    if (category_index < 0 || category_index >= num_categories) {
        printf("Error: Invalid category.\n");
        return;
    }
    if (categories[category_index].num_items >= MAX_ITEMS) {
        printf("Error: Too many items in category.\n");
        return;
    }
    strcpy(categories[category_index].items[categories[category_index].num_items].name, name);
    strcpy(categories[category_index].items[categories[category_index].num_items].description, description);
    categories[category_index].items[categories[category_index].num_items].amount = amount;
    categories[category_index].num_items++;
}

void print_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s\n", categories[i].name);
    }
}

void print_items(int category_index) {
    if (category_index < 0 || category_index >= num_categories) {
        printf("Error: Invalid category.\n");
        return;
    }
    printf("Items in %s:\n", categories[category_index].name);
    for (int i = 0; i < categories[category_index].num_items; i++) {
        printf("%s - $%.2f\n", categories[category_index].items[i].name, categories[category_index].items[i].amount);
    }
}

int main() {
    add_category("Groceries");
    add_category("Entertainment");
    add_item(0, "Milk", "1 gallon", 3.99);
    add_item(0, "Bread", "1 loaf", 2.50);
    add_item(1, "Movie Ticket", "1 ticket", 10.00);
    print_categories();
    print_items(0);
    return 0;
}