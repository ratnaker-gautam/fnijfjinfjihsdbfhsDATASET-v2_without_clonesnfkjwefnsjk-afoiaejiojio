//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CATEGORIES 20
#define MAX_ITEMS 200

typedef struct {
    char name[50];
    int count;
} item_t;

typedef struct {
    char name[50];
    int total;
} category_t;

item_t items[MAX_ITEMS];
category_t categories[MAX_CATEGORIES];

int num_categories = 0;
int num_items = 0;

void add_category(char* name) {
    strcpy(categories[num_categories].name, name);
    categories[num_categories].total = 0;
    num_categories++;
}

void add_item(char* name, char* category) {
    int i;
    for (i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, category) == 0) {
            strcpy(items[num_items].name, name);
            items[num_items].count = 1;
            categories[i].total += 1;
            num_items++;
            return;
        }
    }
    strcpy(categories[num_categories].name, category);
    strcpy(items[num_items].name, name);
    items[num_items].count = 1;
    categories[num_categories].total += 1;
    num_items++;
    num_categories++;
}

void display_categories() {
    int i;
    printf("Categories:\n");
    for (i = 0; i < num_categories; i++) {
        printf("%s - %d items\n", categories[i].name, categories[i].total);
    }
}

void display_items() {
    int i;
    printf("Items:\n");
    for (i = 0; i < num_items; i++) {
        printf("%s - %d\n", items[i].name, items[i].count);
    }
}

int main() {
    add_category("Groceries");
    add_category("Clothing");
    add_item("Milk", "Groceries");
    add_item("Bread", "Groceries");
    add_item("Shirt", "Clothing");
    add_item("Pants", "Clothing");
    display_categories();
    display_items();
    return 0;
}