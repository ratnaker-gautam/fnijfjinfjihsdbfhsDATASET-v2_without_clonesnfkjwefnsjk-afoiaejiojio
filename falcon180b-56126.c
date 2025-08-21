//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 10
#define MAX_TRANSACTIONS 100
#define MAX_CATEGORIES 10
#define MAX_ITEMS 20

typedef struct {
    char name[50];
    double balance;
} Account;

typedef struct {
    char description[100];
    double amount;
    int category;
} Transaction;

typedef struct {
    char name[50];
    int num_items;
    double total_cost;
} Category;

typedef struct {
    char name[50];
    double price;
} Item;

Account accounts[MAX_ACCOUNTS];
Transaction transactions[MAX_TRANSACTIONS];
Category categories[MAX_CATEGORIES];
Item items[MAX_ITEMS];

int num_accounts = 0;
int num_transactions = 0;
int num_categories = 0;
int num_items = 0;

void add_account(char* name, double balance) {
    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].balance = balance;
    num_accounts++;
}

void add_transaction(char* description, double amount, int category) {
    strcpy(transactions[num_transactions].description, description);
    transactions[num_transactions].amount = amount;
    transactions[num_transactions].category = category;
    num_transactions++;
}

void add_category(char* name, int num_items, double total_cost) {
    strcpy(categories[num_categories].name, name);
    categories[num_categories].num_items = num_items;
    categories[num_categories].total_cost = total_cost;
    num_categories++;
}

void add_item(char* name, double price) {
    strcpy(items[num_items].name, name);
    items[num_items].price = price;
    num_items++;
}

void print_accounts() {
    printf("Accounts:\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("%s: $%.2f\n", accounts[i].name, accounts[i].balance);
    }
}

void print_transactions() {
    printf("\nTransactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("%s: $%.2f (%d)\n", transactions[i].description, transactions[i].amount, transactions[i].category);
    }
}

void print_categories() {
    printf("\nCategories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s: $%.2f (%d items)\n", categories[i].name, categories[i].total_cost, categories[i].num_items);
    }
}

void print_items() {
    printf("\nItems:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s: $%.2f\n", items[i].name, items[i].price);
    }
}

int main() {
    // Example usage
    add_account("Checking", 1000.00);
    add_account("Savings", 5000.00);

    add_category("Groceries", 10, 100.00);
    add_category("Entertainment", 5, 200.00);

    add_transaction("Grocery shopping", 50.00, 0);
    add_transaction("Movie ticket", 10.00, 1);

    print_accounts();
    print_transactions();
    print_categories();
    print_items();

    return 0;
}