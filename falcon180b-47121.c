//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 100
#define MAX_ITEMS 1000
#define MAX_NAME_LENGTH 50
#define MAX_PRICE_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char category[MAX_NAME_LENGTH];
    char price[MAX_PRICE_LENGTH];
} item;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int num_items;
    item items[MAX_ITEMS];
} category;

category categories[MAX_CATEGORIES];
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

int get_category_index(char *name) {
    for (int i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

void add_item(char *category, char *name, char *price) {
    int index = get_category_index(category);

    if (index == -1) {
        printf("Error: Category not found.\n");
        return;
    }

    if (categories[index].num_items >= MAX_ITEMS) {
        printf("Error: Too many items in category.\n");
        return;
    }

    strcpy(categories[index].items[categories[index].num_items].name, name);
    strcpy(categories[index].items[categories[index].num_items].category, category);
    strcpy(categories[index].items[categories[index].num_items].price, price);
    categories[index].num_items++;
}

void print_items(char *category) {
    int index = get_category_index(category);

    if (index == -1) {
        printf("Error: Category not found.\n");
        return;
    }

    printf("Items in %s:\n", category);

    for (int i = 0; i < categories[index].num_items; i++) {
        printf("%s - $%.2f\n", categories[index].items[i].name, atof(categories[index].items[i].price));
    }
}

int main() {
    add_category("Groceries");
    add_category("Entertainment");

    add_item("Groceries", "Milk", "3.50");
    add_item("Groceries", "Bread", "2.50");
    add_item("Entertainment", "Movie Ticket", "10.00");

    print_items("Groceries");
    print_items("Entertainment");

    return 0;
}