//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CATEGORIES 100
#define MAX_ITEMS 1000

typedef struct {
    char name[50];
    int balance;
} Category;

typedef struct {
    char name[50];
    int category_id;
    int amount;
} Item;

Category categories[MAX_CATEGORIES];
Item items[MAX_ITEMS];
int num_categories = 0;
int num_items = 0;

void add_category(char* name) {
    strcpy(categories[num_categories].name, name);
    categories[num_categories].balance = 0;
    num_categories++;
}

int get_category_id(char* name) {
    for (int i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void add_item(char* category_name, char* item_name, int amount) {
    int category_id = get_category_id(category_name);
    if (category_id == -1) {
        add_category(category_name);
        category_id = num_categories - 1;
    }
    strcpy(items[num_items].name, item_name);
    items[num_items].category_id = category_id;
    items[num_items].amount = amount;
    num_items++;
    categories[category_id].balance += amount;
}

void print_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%d. %s (Balance: $%d)\n", i+1, categories[i].name, categories[i].balance);
    }
}

void print_items() {
    printf("\nItems:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%d. %s ($%d) - Category: %s\n", i+1, items[i].name, items[i].amount, categories[items[i].category_id].name);
    }
}

int main() {
    add_category("Groceries");
    add_category("Entertainment");
    add_item("Groceries", "Milk", 5);
    add_item("Entertainment", "Movie", 10);
    add_item("Groceries", "Bread", 3);
    print_categories();
    print_items();
    return 0;
}