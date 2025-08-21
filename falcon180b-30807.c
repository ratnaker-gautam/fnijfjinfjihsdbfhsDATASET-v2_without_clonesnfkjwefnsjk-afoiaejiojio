//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 10
#define MAX_ITEMS 50
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int amount;
} Item;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int num_items;
    Item items[MAX_ITEMS];
} Category;

void add_item(Category* cat, char* name, int amount) {
    if (cat->num_items >= MAX_ITEMS) {
        printf("Error: Cannot add more items to category.\n");
        return;
    }
    strcpy(cat->items[cat->num_items].name, name);
    cat->items[cat->num_items].amount = amount;
    cat->num_items++;
}

void print_items(Category* cat) {
    printf("Category: %s\n", cat->name);
    for (int i = 0; i < cat->num_items; i++) {
        printf("%s: $%d\n", cat->items[i].name, cat->items[i].amount);
    }
}

void add_category(Category* categories, int num_categories, char* name) {
    if (num_categories >= MAX_CATEGORIES) {
        printf("Error: Cannot add more categories.\n");
        return;
    }
    strcpy(categories[num_categories].name, name);
    categories[num_categories].num_items = 0;
    num_categories++;
}

void print_categories(Category* categories, int num_categories) {
    for (int i = 0; i < num_categories; i++) {
        printf("%s:\n", categories[i].name);
        print_items(categories + i);
    }
}

int main() {
    Category categories[MAX_CATEGORIES];
    int num_categories = 0;

    add_category(categories, num_categories, "Groceries");
    add_item(categories + num_categories - 1, "Milk", 3);
    add_item(categories + num_categories - 1, "Bread", 2);
    add_item(categories + num_categories - 1, "Eggs", 1);

    add_category(categories, num_categories, "Entertainment");
    add_item(categories + num_categories - 1, "Movies", 10);
    add_item(categories + num_categories - 1, "Dining Out", 20);

    print_categories(categories, num_categories);

    return 0;
}