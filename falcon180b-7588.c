//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_CATEGORIES 50
#define MAX_NAME_LEN 50
#define MAX_CATEGORY_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    double price;
    char category[MAX_CATEGORY_LEN];
} item_t;

typedef struct {
    char name[MAX_CATEGORY_LEN];
    int num_items;
    item_t items[MAX_ITEMS];
} category_t;

int num_categories = 0;
category_t categories[MAX_CATEGORIES];

void add_category(char* name) {
    if (num_categories >= MAX_CATEGORIES) {
        printf("Error: Maximum number of categories reached.\n");
        return;
    }
    strcpy(categories[num_categories].name, name);
    categories[num_categories].num_items = 0;
    num_categories++;
}

void add_item(char* category_name, char* item_name, double price) {
    int i;
    for (i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, category_name) == 0) {
            strcpy(categories[i].items[categories[i].num_items].name, item_name);
            categories[i].items[categories[i].num_items].price = price;
            categories[i].num_items++;
            return;
        }
    }
    printf("Error: Category not found.\n");
}

void print_categories() {
    int i;
    for (i = 0; i < num_categories; i++) {
        printf("%s (%d items)\n", categories[i].name, categories[i].num_items);
    }
}

void print_items(char* category_name) {
    int i, j;
    for (i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, category_name) == 0) {
            printf("Items in category %s:\n", category_name);
            for (j = 0; j < categories[i].num_items; j++) {
                printf("%s - $%.2f\n", categories[i].items[j].name, categories[i].items[j].price);
            }
            return;
        }
    }
    printf("Error: Category not found.\n");
}

int main() {
    add_category("Groceries");
    add_category("Entertainment");
    add_item("Groceries", "Milk", 3.50);
    add_item("Groceries", "Bread", 2.50);
    add_item("Entertainment", "Movie Ticket", 10.00);
    print_categories();
    print_items("Groceries");
    print_items("Entertainment");
    return 0;
}