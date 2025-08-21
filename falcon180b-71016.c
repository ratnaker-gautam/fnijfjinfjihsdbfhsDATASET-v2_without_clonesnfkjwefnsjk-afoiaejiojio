//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 10
#define MAX_ITEMS 100

typedef struct {
    char name[20];
    float amount;
} Item;

typedef struct {
    char name[20];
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
    printf("Category added.\n");
}

void add_item(Category* categories, int num_categories, char* category_name, char* item_name, float amount) {
    for (int i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, category_name) == 0) {
            strcpy(categories[i].items[categories[i].num_items].name, item_name);
            categories[i].items[categories[i].num_items].amount = amount;
            categories[i].num_items++;
            printf("Item added.\n");
            return;
        }
    }

    printf("Category not found.\n");
}

void display_categories(Category* categories, int num_categories) {
    for (int i = 0; i < num_categories; i++) {
        printf("%s:\n", categories[i].name);
        for (int j = 0; j < categories[i].num_items; j++) {
            printf("\t%s - $%.2f\n", categories[i].items[j].name, categories[i].items[j].amount);
        }
        printf("\n");
    }
}

int main() {
    Category categories[MAX_CATEGORIES];
    int num_categories = 0;

    add_category(categories, num_categories, "Food");
    add_category(categories, num_categories, "Clothing");
    add_category(categories, num_categories, "Entertainment");

    add_item(categories, num_categories, "Food", "Groceries", 200.00);
    add_item(categories, num_categories, "Food", "Dining Out", 50.00);
    add_item(categories, num_categories, "Clothing", "Shoes", 75.00);
    add_item(categories, num_categories, "Entertainment", "Movies", 25.00);

    display_categories(categories, num_categories);

    return 0;
}