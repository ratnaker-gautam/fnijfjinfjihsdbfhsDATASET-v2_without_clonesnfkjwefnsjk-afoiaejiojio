//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CATEGORIES 10
#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float amount;
} Item;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int num_items;
    Item items[MAX_ITEMS];
} Category;

Category categories[MAX_CATEGORIES];
int num_categories;

void add_category(char *name) {
    if (num_categories >= MAX_CATEGORIES) {
        printf("Error: Too many categories.\n");
        return;
    }
    strcpy(categories[num_categories].name, name);
    categories[num_categories].num_items = 0;
    num_categories++;
}

void add_item(int category_index, char *name, float amount) {
    if (category_index < 0 || category_index >= num_categories) {
        printf("Error: Invalid category.\n");
        return;
    }
    if (categories[category_index].num_items >= MAX_ITEMS) {
        printf("Error: Too many items in category.\n");
        return;
    }
    strcpy(categories[category_index].items[categories[category_index].num_items].name, name);
    categories[category_index].items[categories[category_index].num_items].amount = amount;
    categories[category_index].num_items++;
}

void print_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s: ", categories[i].name);
        for (int j = 0; j < categories[i].num_items; j++) {
            printf("%s $%.2f ", categories[i].items[j].name, categories[i].items[j].amount);
        }
        printf("\n");
    }
}

int main() {
    add_category("Food");
    add_category("Clothing");
    add_category("Entertainment");
    add_item(0, "Groceries", 100.00);
    add_item(0, "Restaurant", 50.00);
    add_item(1, "Shirts", 20.00);
    add_item(1, "Pants", 30.00);
    add_item(2, "Movies", 10.00);
    print_categories();
    return 0;
}