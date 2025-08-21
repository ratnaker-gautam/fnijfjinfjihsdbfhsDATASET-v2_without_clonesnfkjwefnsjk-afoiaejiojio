//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 10
#define MAX_ITEMS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    double amount;
} item_t;

typedef struct {
    char name[MAX_NAME_LEN];
    int num_items;
    item_t items[MAX_ITEMS];
} category_t;

category_t categories[MAX_CATEGORIES];
int num_categories;

void add_category(char* name) {
    if (num_categories >= MAX_CATEGORIES) {
        printf("Error: Too many categories.\n");
        return;
    }
    strcpy(categories[num_categories].name, name);
    categories[num_categories].num_items = 0;
    num_categories++;
}

int get_category_index(char* name) {
    for (int i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void add_item(int category_index, double amount) {
    if (category_index < 0 || category_index >= num_categories) {
        printf("Error: Invalid category.\n");
        return;
    }
    if (categories[category_index].num_items >= MAX_ITEMS) {
        printf("Error: Too many items.\n");
        return;
    }
    strcpy(categories[category_index].items[categories[category_index].num_items].name, "");
    categories[category_index].items[categories[category_index].num_items].amount = amount;
    categories[category_index].num_items++;
}

void print_category(int category_index) {
    if (category_index < 0 || category_index >= num_categories) {
        printf("Error: Invalid category.\n");
        return;
    }
    printf("Category: %s\n", categories[category_index].name);
    printf("Number of items: %d\n", categories[category_index].num_items);
    for (int i = 0; i < categories[category_index].num_items; i++) {
        printf("Item %d: %.2f\n", i+1, categories[category_index].items[i].amount);
    }
}

void print_all_categories() {
    for (int i = 0; i < num_categories; i++) {
        print_category(i);
    }
}

int main() {
    add_category("Food");
    add_category("Entertainment");
    add_item(0, 10.50);
    add_item(0, 15.25);
    add_item(1, 25.00);
    print_all_categories();
    return 0;
}