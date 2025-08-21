//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 100
#define MAX_ITEMS 1000
#define MAX_NAME_LENGTH 50

// Define the data structures
typedef struct {
    char name[MAX_NAME_LENGTH];
    float amount;
} Item;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int count;
    Item items[MAX_ITEMS];
} Category;

Category categories[MAX_CATEGORIES];
int num_categories = 0;

// Function to add a new category
void add_category(char *name) {
    if (num_categories >= MAX_CATEGORIES) {
        printf("Error: Too many categories.\n");
        return;
    }

    strcpy(categories[num_categories].name, name);
    num_categories++;
}

// Function to add a new item to a category
void add_item(char *category_name, char *item_name, float amount) {
    int i, found = 0;

    for (i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, category_name) == 0) {
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Error: Category not found.\n");
        return;
    }

    int count = categories[i].count;
    Item *item = &categories[i].items[count];

    strcpy(item->name, item_name);
    item->amount = amount;

    categories[i].count++;
}

// Function to print the expenses for a category
void print_category(char *category_name) {
    int i, found = 0;

    for (i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, category_name) == 0) {
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Error: Category not found.\n");
        return;
    }

    printf("Category: %s\n", categories[i].name);
    printf("Items:\n");

    int count = categories[i].count;
    Item *item = categories[i].items;

    while (count-- > 0) {
        printf(" - %s: $%.2f\n", item->name, item->amount);
        item++;
    }
}

// Function to print all categories and their expenses
void print_all_categories() {
    printf("Categories:\n");

    int i, count;
    Category *category = categories;

    while (i < num_categories) {
        printf(" - %s\n", category->name);
        count = category->count;
        Item *item = category->items;

        while (count-- > 0) {
            printf("   - %s: $%.2f\n", item->name, item->amount);
            item++;
        }

        category++;
        i++;
    }
}

int main() {
    // Example usage
    add_category("Groceries");
    add_category("Entertainment");

    add_item("Groceries", "Milk", 3.50);
    add_item("Groceries", "Eggs", 2.00);
    add_item("Entertainment", "Movie Ticket", 10.00);

    print_category("Groceries");
    print_category("Entertainment");

    print_all_categories();

    return 0;
}