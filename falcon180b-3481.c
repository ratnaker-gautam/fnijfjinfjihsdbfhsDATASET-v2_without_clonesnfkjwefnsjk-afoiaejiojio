//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CATEGORIES 100
#define MAX_ITEMS 1000

typedef struct {
    char name[50];
    int count;
} Category;

typedef struct {
    char name[50];
    float price;
    char category[50];
} Item;

Category categories[MAX_CATEGORIES];
int num_categories = 0;

Item items[MAX_ITEMS];
int num_items = 0;

void add_category(char* name) {
    strcpy(categories[num_categories].name, name);
    categories[num_categories].count = 0;
    num_categories++;
}

int get_category_index(char* name) {
    for (int i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, name) == 0) {
            return i;
        }
    }
    add_category(name);
    return num_categories - 1;
}

void add_item(char* name, float price, char* category) {
    strcpy(items[num_items].name, name);
    items[num_items].price = price;
    strcpy(items[num_items].category, category);
    num_items++;
}

void print_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s: %d items\n", categories[i].name, categories[i].count);
    }
}

void print_items_by_category(char* category) {
    int index = get_category_index(category);
    printf("Items in %s:\n", category);
    for (int i = 0; i < num_items; i++) {
        if (strcmp(items[i].category, category) == 0) {
            printf("%s: $%.2f\n", items[i].name, items[i].price);
            categories[index].count++;
        }
    }
}

void print_items() {
    printf("Items:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s: $%.2f (%s)\n", items[i].name, items[i].price, items[i].category);
    }
}

int main() {
    add_category("Food");
    add_category("Clothing");
    add_category("Entertainment");

    add_item("Groceries", 100.00, "Food");
    add_item("Fast Food", 10.00, "Food");
    add_item("Shirt", 20.00, "Clothing");
    add_item("Movie Ticket", 8.00, "Entertainment");

    print_categories();
    print_items_by_category("Food");
    print_items_by_category("Clothing");
    print_items_by_category("Entertainment");
    print_items();

    return 0;
}