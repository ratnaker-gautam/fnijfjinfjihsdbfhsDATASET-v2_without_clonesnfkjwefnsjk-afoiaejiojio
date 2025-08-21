//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 10
#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float amount;
} Item;

typedef struct {
    char name[MAX_NAME_LENGTH];
    Item items[MAX_ITEMS];
    int num_items;
} Category;

Category categories[MAX_CATEGORIES];
int num_categories;

void add_category(char *name) {
    Category *category = &categories[num_categories++];
    strcpy(category->name, name);
    category->num_items = 0;
}

void add_item(char *category_name, char *item_name, float amount) {
    int i;
    for (i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, category_name) == 0) {
            Category *category = &categories[i];
            if (category->num_items >= MAX_ITEMS) {
                printf("Error: category '%s' is full.\n", category->name);
                return;
            }
            Item *item = &category->items[category->num_items++];
            strcpy(item->name, item_name);
            item->amount = amount;
            return;
        }
    }
    printf("Error: category '%s' not found.\n", category_name);
}

void print_category(char *name) {
    int i;
    for (i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, name) == 0) {
            printf("Category: %s\n", categories[i].name);
            printf("Items:\n");
            int j;
            for (j = 0; j < categories[i].num_items; j++) {
                printf("%s: $%.2f\n", categories[i].items[j].name, categories[i].items[j].amount);
            }
            return;
        }
    }
    printf("Category '%s' not found.\n", name);
}

int main() {
    add_category("Groceries");
    add_category("Entertainment");
    add_item("Groceries", "Milk", 2.50);
    add_item("Groceries", "Bread", 3.00);
    add_item("Entertainment", "Movie Ticket", 10.00);
    print_category("Groceries");
    print_category("Entertainment");
    return 0;
}