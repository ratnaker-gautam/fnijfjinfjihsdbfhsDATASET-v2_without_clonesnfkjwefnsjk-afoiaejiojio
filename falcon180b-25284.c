//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CATEGORIES 20
#define MAX_ITEMS_PER_CATEGORY 100
#define MAX_ITEM_NAME_LENGTH 50

typedef struct {
    char name[MAX_ITEM_NAME_LENGTH];
    double price;
} Item;

typedef struct {
    char name[MAX_ITEM_NAME_LENGTH];
    Item items[MAX_ITEMS_PER_CATEGORY];
    int num_items;
} Category;

Category categories[MAX_CATEGORIES];
int num_categories;

void add_category(char* name) {
    strcpy(categories[num_categories].name, name);
    categories[num_categories].num_items = 0;
    num_categories++;
}

void add_item(int category_index, char* name, double price) {
    strcpy(categories[category_index].items[categories[category_index].num_items].name, name);
    categories[category_index].items[categories[category_index].num_items].price = price;
    categories[category_index].num_items++;
}

void print_categories() {
    for (int i = 0; i < num_categories; i++) {
        printf("%s:\n", categories[i].name);
        for (int j = 0; j < categories[i].num_items; j++) {
            printf("%s - $%.2f\n", categories[i].items[j].name, categories[i].items[j].price);
        }
        printf("\n");
    }
}

void print_total_expenses() {
    double total_expenses = 0;
    for (int i = 0; i < num_categories; i++) {
        for (int j = 0; j < categories[i].num_items; j++) {
            total_expenses += categories[i].items[j].price;
        }
    }
    printf("Total expenses: $%.2f\n", total_expenses);
}

int main() {
    add_category("Groceries");
    add_category("Clothing");
    add_category("Electronics");

    add_item(0, "Milk", 3.99);
    add_item(0, "Bread", 2.49);
    add_item(0, "Eggs", 1.99);
    add_item(1, "T-Shirt", 19.99);
    add_item(1, "Jeans", 49.99);
    add_item(2, "Laptop", 799.99);

    print_categories();
    print_total_expenses();

    return 0;
}