//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 10
#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float amount;
    char category[MAX_NAME_LENGTH];
} item;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int num_items;
    item items[MAX_ITEMS];
} category;

void add_category(category* categories, int num_categories, char* name) {
    strcpy(categories[num_categories].name, name);
    categories[num_categories].num_items = 0;
}

void add_item(category* categories, int num_categories, char* name, float amount, char* category_name) {
    int category_index = -1;
    for (int i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, category_name) == 0) {
            category_index = i;
            break;
        }
    }
    if (category_index == -1) {
        add_category(categories, num_categories, category_name);
        category_index = num_categories - 1;
    }
    strcpy(categories[category_index].items[categories[category_index].num_items].name, name);
    categories[category_index].items[categories[category_index].num_items].amount = amount;
    categories[category_index].num_items++;
}

void print_categories(category* categories, int num_categories) {
    for (int i = 0; i < num_categories; i++) {
        printf("Category: %s\n", categories[i].name);
        for (int j = 0; j < categories[i].num_items; j++) {
            printf("Item: %s, Amount: $%.2f\n", categories[i].items[j].name, categories[i].items[j].amount);
        }
    }
}

int main() {
    category categories[MAX_CATEGORIES];
    int num_categories = 0;
    add_category(categories, num_categories, "Groceries");
    add_item(categories, num_categories, "Milk", 2.99, "Groceries");
    add_item(categories, num_categories, "Bread", 3.49, "Groceries");
    add_category(categories, num_categories, "Entertainment");
    add_item(categories, num_categories, "Movie Ticket", 9.99, "Entertainment");
    add_item(categories, num_categories, "Concert Ticket", 49.99, "Entertainment");
    print_categories(categories, num_categories);
    return 0;
}