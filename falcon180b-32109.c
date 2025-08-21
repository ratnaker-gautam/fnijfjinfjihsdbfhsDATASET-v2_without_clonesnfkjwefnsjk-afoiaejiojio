//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 10
#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float cost;
    int category;
} Item;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int num_items;
    Item items[MAX_ITEMS];
} Category;

void add_category(Category* categories, int num_categories, char* name) {
    strcpy(categories[num_categories].name, name);
    categories[num_categories].num_items = 0;
}

void add_item(Category* categories, int num_categories, int category_index, char* name, float cost) {
    categories[category_index].items[categories[category_index].num_items++] = (Item) {
       .name = strdup(name),
       .cost = cost,
       .category = category_index
    };
}

void print_categories(Category* categories, int num_categories) {
    for (int i = 0; i < num_categories; i++) {
        printf("%s:\n", categories[i].name);
        for (int j = 0; j < categories[i].num_items; j++) {
            printf("\t%s: $%.2f\n", categories[i].items[j].name, categories[i].items[j].cost);
        }
    }
}

int main() {
    Category categories[MAX_CATEGORIES];
    int num_categories = 0;

    add_category(categories, num_categories, "Food");
    add_category(categories, num_categories, "Clothing");
    add_category(categories, num_categories, "Entertainment");

    add_item(categories, num_categories, 0, "Groceries", 100.00);
    add_item(categories, num_categories, 0, "Restaurant", 50.00);
    add_item(categories, num_categories, 1, "Shirt", 20.00);
    add_item(categories, num_categories, 1, "Pants", 30.00);
    add_item(categories, num_categories, 2, "Movie", 10.00);

    print_categories(categories, num_categories);

    return 0;
}