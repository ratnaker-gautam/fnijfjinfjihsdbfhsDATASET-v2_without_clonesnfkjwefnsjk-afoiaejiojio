//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TRANSACTIONS 1000
#define MAX_CATEGORIES 50
#define MAX_NAME_LENGTH 50
#define MAX_AMOUNT_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    int category;
    double amount;
} transaction;

int num_transactions = 0;
transaction transactions[MAX_TRANSACTIONS];

int num_categories = 0;
char categories[MAX_CATEGORIES][MAX_NAME_LENGTH];

void add_transaction(char* name, int category, double amount) {
    if (num_transactions >= MAX_TRANSACTIONS) {
        printf("Error: Maximum number of transactions reached.\n");
        return;
    }

    if (num_categories >= MAX_CATEGORIES) {
        printf("Error: Maximum number of categories reached.\n");
        return;
    }

    strcpy(transactions[num_transactions].name, name);
    transactions[num_transactions].category = category;
    transactions[num_transactions].amount = amount;

    num_transactions++;
}

void add_category(char* name) {
    if (num_categories >= MAX_CATEGORIES) {
        printf("Error: Maximum number of categories reached.\n");
        return;
    }

    strcpy(categories[num_categories], name);
    num_categories++;
}

void print_transactions() {
    printf("Transaction Report\n");
    printf("=================\n");

    for (int i = 0; i < num_transactions; i++) {
        printf("%-30s %-20s $%.2f\n", transactions[i].name, categories[transactions[i].category], transactions[i].amount);
    }
}

void print_categories() {
    printf("Category Report\n");
    printf("===============\n");

    for (int i = 0; i < num_categories; i++) {
        printf("%s\n", categories[i]);
    }
}

int main() {
    add_category("Food");
    add_category("Transportation");
    add_category("Entertainment");

    add_transaction("Groceries", 0, 50.00);
    add_transaction("Gas", 1, 30.00);
    add_transaction("Movie", 2, 10.00);

    print_transactions();
    print_categories();

    return 0;
}