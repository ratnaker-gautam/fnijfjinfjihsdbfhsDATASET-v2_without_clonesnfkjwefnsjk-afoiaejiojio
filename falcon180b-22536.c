//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CATEGORIES 100
#define MAX_ITEMS 1000
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    double amount;
} item_t;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int num_items;
    item_t items[MAX_ITEMS];
} category_t;

category_t categories[MAX_CATEGORIES];
int num_categories;

void add_category(char* name) {
    int i;
    for (i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, name) == 0) {
            printf("Category already exists.\n");
            return;
        }
    }
    strcpy(categories[num_categories].name, name);
    categories[num_categories].num_items = 0;
    num_categories++;
}

void add_item(char* category_name, char* item_name, double amount) {
    int i;
    for (i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, category_name) == 0) {
            strcpy(categories[i].items[categories[i].num_items].name, item_name);
            categories[i].items[categories[i].num_items].amount = amount;
            categories[i].num_items++;
            return;
        }
    }
    printf("Category not found.\n");
}

void print_categories() {
    int i;
    for (i = 0; i < num_categories; i++) {
        printf("%s: ", categories[i].name);
        int j;
        for (j = 0; j < categories[i].num_items; j++) {
            printf("%s %.2f ", categories[i].items[j].name, categories[i].items[j].amount);
        }
        printf("\n");
    }
}

int main() {
    add_category("Food");
    add_category("Clothing");
    add_item("Food", "Groceries", 100.00);
    add_item("Food", "Eating Out", 50.00);
    add_item("Clothing", "Shirts", 30.00);
    add_item("Clothing", "Pants", 40.00);
    print_categories();
    return 0;
}