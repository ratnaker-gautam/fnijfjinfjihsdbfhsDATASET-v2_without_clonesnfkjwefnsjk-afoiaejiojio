//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 10
#define MAX_CATEGORIES 10
#define MAX_ITEMS 100

typedef struct {
    char name[50];
    double balance;
} Account;

typedef struct {
    char name[50];
    int category;
} Category;

typedef struct {
    char name[50];
    double price;
    int category;
} Item;

int num_accounts, num_categories, num_items;
Account accounts[MAX_ACCOUNTS];
Category categories[MAX_CATEGORIES];
Item items[MAX_ITEMS];

void add_account(char* name, double balance) {
    num_accounts++;
    strcpy(accounts[num_accounts-1].name, name);
    accounts[num_accounts-1].balance = balance;
}

void add_category(char* name, int category_id) {
    num_categories++;
    strcpy(categories[num_categories-1].name, name);
    categories[num_categories-1].category = category_id;
}

void add_item(char* name, double price, int category_id) {
    num_items++;
    strcpy(items[num_items-1].name, name);
    items[num_items-1].price = price;
    items[num_items-1].category = category_id;
}

void print_accounts() {
    printf("Accounts:\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("%s: $%.2f\n", accounts[i].name, accounts[i].balance);
    }
}

void print_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s: %d\n", categories[i].name, categories[i].category);
    }
}

void print_items() {
    printf("Items:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s: $%.2f (%d)\n", items[i].name, items[i].price, items[i].category);
    }
}

int main() {
    add_account("Checking", 1000.00);
    add_account("Savings", 5000.00);
    add_category("Food", 1);
    add_category("Clothing", 2);
    add_item("Milk", 3.99, 1);
    add_item("Bread", 2.50, 1);
    add_item("Shirt", 19.99, 2);
    add_item("Pants", 29.99, 2);

    print_accounts();
    print_categories();
    print_items();

    return 0;
}