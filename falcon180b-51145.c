//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CATEGORIES 10
#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define MAX_PRICE_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char category[MAX_NAME_LEN];
    char price[MAX_PRICE_LEN];
} Item;

typedef struct {
    char name[MAX_NAME_LEN];
    int num_items;
    Item items[MAX_ITEMS];
} Category;

Category categories[MAX_CATEGORIES];
int num_categories = 0;

void add_category(char* name) {
    strcpy(categories[num_categories].name, name);
    num_categories++;
}

void add_item(char* category_name, char* name, char* price) {
    int i;
    for (i = 0; i < num_categories; i++) {
        if (!strcmp(categories[i].name, category_name)) {
            strcpy(categories[i].items[categories[i].num_items].name, name);
            strcpy(categories[i].items[categories[i].num_items].category, category_name);
            strcpy(categories[i].items[categories[i].num_items].price, price);
            categories[i].num_items++;
            return;
        }
    }
    printf("Category not found.\n");
}

void print_items(char* category_name) {
    int i;
    for (i = 0; i < num_categories; i++) {
        if (!strcmp(categories[i].name, category_name)) {
            printf("Category: %s\n", categories[i].name);
            printf("Items:\n");
            int j;
            for (j = 0; j < categories[i].num_items; j++) {
                printf("- %s (%s) - $%.2f\n", categories[i].items[j].name, categories[i].items[j].category, atof(categories[i].items[j].price));
            }
            return;
        }
    }
    printf("Category not found.\n");
}

int main() {
    add_category("Groceries");
    add_category("Clothing");
    add_item("Groceries", "Milk", "2.99");
    add_item("Groceries", "Eggs", "1.99");
    add_item("Clothing", "Shirt", "19.99");
    add_item("Clothing", "Pants", "29.99");
    print_items("Groceries");
    print_items("Clothing");
    return 0;
}