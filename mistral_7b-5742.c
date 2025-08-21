//MISTRAL-7B DATASET v1.0 Category: Personal Finance Planner ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

#define MAX_CATEGORIES 10
#define MAX_ITEMS 50

typedef struct {
    char name[50];
    float amount;
} Item;

typedef struct {
    char category[50];
    Item items[MAX_ITEMS];
    int num_items;
} Category;

Category categories[MAX_CATEGORIES];
int num_categories = 0;

void add_category(char *name) {
    if (num_categories >= MAX_CATEGORIES) {
        printf("Too many categories.\n");
        return;
    }

    strcpy(categories[num_categories].category, name);
    categories[num_categories].num_items = 0;
    num_categories++;
}

void add_item(int category_index, char *name, float amount) {
    if (categories[category_index].num_items >= MAX_ITEMS) {
        printf("Too many items in this category.\n");
        return;
    }

    strcpy(categories[category_index].items[categories[category_index].num_items].name, name);
    categories[category_index].items[categories[category_index].num_items].amount = amount;
    categories[category_index].num_items++;
}

void print_categories() {
    for (int i = 0; i < num_categories; i++) {
        printf("%s:\n", categories[i].category);
        for (int j = 0; j < categories[i].num_items; j++) {
            printf("%s: %f\n", categories[i].items[j].name, categories[i].items[j].amount);
        }
        printf("\n");
    }
}

int main() {
    add_category("Food");
    add_category("Housing");

    add_item(0, "Groceries", 100.0);
    add_item(0, "Eating out", 50.0);

    add_item(1, "Rent", 1000.0);
    add_item(1, "Utilities", 150.0);

    print_categories();

    return 0;
}