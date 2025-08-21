//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 10
#define MAX_ITEMS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    float amount;
} Item;

typedef struct {
    char name[MAX_NAME_LEN];
    int num_items;
    Item items[MAX_ITEMS];
} Category;

void add_category(Category* categories, int num_categories, char* name) {
    for (int i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, name) == 0) {
            printf("Category already exists.\n");
            return;
        }
    }
    strcpy(categories[num_categories].name, name);
    categories[num_categories].num_items = 0;
    num_categories++;
}

void add_item(Category* categories, int num_categories, char* category_name, char* item_name, float amount) {
    for (int i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, category_name) == 0) {
            strcpy(categories[i].items[categories[i].num_items].name, item_name);
            categories[i].items[categories[i].num_items].amount = amount;
            categories[i].num_items++;
            break;
        }
    }
}

void print_categories(Category* categories, int num_categories) {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s\n", categories[i].name);
        printf("Items:\n");
        for (int j = 0; j < categories[i].num_items; j++) {
            printf("%s - $%.2f\n", categories[i].items[j].name, categories[i].items[j].amount);
        }
        printf("\n");
    }
}

int main() {
    Category categories[MAX_CATEGORIES];
    int num_categories = 0;

    add_category(categories, num_categories, "Groceries");
    add_category(categories, num_categories, "Entertainment");
    add_category(categories, num_categories, "Clothing");

    add_item(categories, num_categories, "Groceries", "Milk", 3.99);
    add_item(categories, num_categories, "Groceries", "Bread", 2.50);
    add_item(categories, num_categories, "Entertainment", "Movie Ticket", 10.00);
    add_item(categories, num_categories, "Clothing", "T-Shirt", 20.00);

    print_categories(categories, num_categories);

    return 0;
}