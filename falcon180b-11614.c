//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CATEGORIES 100
#define MAX_ITEMS 1000
#define MAX_NAME_LEN 50
#define MAX_AMOUNT_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char category[MAX_NAME_LEN];
    char amount[MAX_AMOUNT_LEN];
} Item;

int num_categories = 0;
char categories[MAX_CATEGORIES][MAX_NAME_LEN];
int num_items = 0;
Item items[MAX_ITEMS];

void add_category(char *name) {
    strcpy(categories[num_categories], name);
    num_categories++;
}

void add_item(char *name, char *category, char *amount) {
    strcpy(items[num_items].name, name);
    strcpy(items[num_items].category, category);
    strcpy(items[num_items].amount, amount);
    num_items++;
}

void print_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s\n", categories[i]);
    }
}

void print_items() {
    printf("\nItems:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s - %s - %s\n", items[i].name, items[i].category, items[i].amount);
    }
}

int main() {
    add_category("Food");
    add_category("Clothing");
    add_category("Entertainment");

    add_item("Groceries", "Food", "100");
    add_item("Restaurant", "Food", "50");
    add_item("Shirt", "Clothing", "30");
    add_item("Movie Ticket", "Entertainment", "10");

    print_categories();
    print_items();

    return 0;
}