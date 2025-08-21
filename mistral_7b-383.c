//MISTRAL-7B DATASET v1.0 Category: Personal Finance Planner ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 10
#define MAX_ITEMS 50

typedef struct {
    char name[50];
    float amount;
    int category;
} Item;

typedef struct {
    char name[50];
    Item items[MAX_ITEMS];
    int num_items;
} Category;

Category categories[MAX_CATEGORIES];
int num_categories = 0;

void add_category(char *name) {
    if (num_categories >= MAX_CATEGORIES) {
        printf("Error: Max number of categories reached.\n");
        return;
    }

    strcpy(categories[num_categories].name, name);
    categories[num_categories].num_items = 0;
}

void add_item(int category, char *name, float amount) {
    if (categories[category].num_items >= MAX_ITEMS) {
        printf("Error: Max number of items reached in category '%s'.\n", categories[category].name);
        return;
    }

    strcpy(categories[category].items[categories[category].num_items].name, name);
    categories[category].items[categories[category].num_items].amount = amount;
    categories[category].items[categories[category].num_items++].category = category;
}

void print_report() {
    float total = 0;

    printf("--- Personal Finance Report ---\n");
    printf("Category\tName\tAmount\n");

    for (int i = 0; i < num_categories; i++) {
        printf("%s\t", categories[i].name);
        for (int j = 0; j < categories[i].num_items; j++) {
            printf("%s\t%.2f\t", categories[i].items[j].name, categories[i].items[j].amount);
            total += categories[i].items[j].amount;
        }
        printf("\n");
    }

    printf("Total:\t%.2f\n", total);
}

int main() {
    add_category("Groceries");
    add_category("Housing");

    add_item(0, "Milk", 2.5);
    add_item(0, "Bread", 1.5);
    add_item(0, "Eggs", 3.0);

    add_item(1, "Mortgage", 1000.0);
    add_item(1, "Rent", 500.0);

    print_report();

    return 0;
}