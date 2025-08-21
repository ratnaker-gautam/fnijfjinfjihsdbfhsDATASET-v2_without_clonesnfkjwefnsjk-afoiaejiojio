//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 10
#define MAX_ITEMS 100

typedef struct {
    char name[50];
    float amount;
    int category;
} item;

typedef struct {
    char name[50];
    item items[MAX_ITEMS];
    int num_items;
} category;

category categories[MAX_CATEGORIES];
int num_categories;

void add_category(char* name) {
    if (num_categories >= MAX_CATEGORIES) {
        printf("Error: Too many categories.\n");
        return;
    }
    categories[num_categories].name[0] = '\0';
    strcpy(categories[num_categories].name, name);
    num_categories++;
}

int get_category_index(char* name) {
    for (int i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void add_item(int category_index, char* name, float amount) {
    if (category_index < 0 || category_index >= num_categories) {
        printf("Error: Invalid category.\n");
        return;
    }
    if (categories[category_index].num_items >= MAX_ITEMS) {
        printf("Error: Too many items in category.\n");
        return;
    }
    categories[category_index].items[categories[category_index].num_items].name[0] = '\0';
    strcpy(categories[category_index].items[categories[category_index].num_items].name, name);
    categories[category_index].items[categories[category_index].num_items].amount = amount;
    categories[category_index].num_items++;
}

void print_category(int category_index) {
    if (category_index < 0 || category_index >= num_categories) {
        printf("Error: Invalid category.\n");
        return;
    }
    printf("Category: %s\n", categories[category_index].name);
    printf("Items:\n");
    for (int i = 0; i < categories[category_index].num_items; i++) {
        printf("- %s: $%.2f\n", categories[category_index].items[i].name, categories[category_index].items[i].amount);
    }
}

int main() {
    add_category("Groceries");
    add_category("Entertainment");
    add_item(0, "Milk", 3.99);
    add_item(0, "Bread", 2.50);
    add_item(1, "Movie Ticket", 10.00);
    print_category(0);
    print_category(1);
    return 0;
}