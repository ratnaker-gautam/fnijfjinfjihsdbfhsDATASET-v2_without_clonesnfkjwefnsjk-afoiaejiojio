//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 100
#define MAX_ITEMS 1000
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    double amount;
} item_t;

typedef struct {
    char name[MAX_NAME_LEN];
    int num_items;
    item_t items[MAX_ITEMS];
} category_t;

category_t categories[MAX_CATEGORIES];
int num_categories;

void add_category(char* name) {
    num_categories++;
    strcpy(categories[num_categories-1].name, name);
    categories[num_categories-1].num_items = 0;
}

void add_item(int category_index, char* name, double amount) {
    categories[category_index].items[categories[category_index].num_items++] = (item_t) {
       .name = strdup(name),
       .amount = amount
    };
}

void print_categories() {
    for (int i = 0; i < num_categories; i++) {
        printf("%s:\n", categories[i].name);
        for (int j = 0; j < categories[i].num_items; j++) {
            printf("\t%s: $%.2f\n", categories[i].items[j].name, categories[i].items[j].amount);
        }
    }
}

int main() {
    add_category("Food");
    add_category("Entertainment");

    add_item(0, "Groceries", 100.00);
    add_item(0, "Dining Out", 50.00);
    add_item(1, "Movies", 20.00);
    add_item(1, "Video Games", 60.00);

    print_categories();

    return 0;
}