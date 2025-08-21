//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 10
#define MAX_CATEGORIES 20
#define MAX_TRANSACTIONS 100

typedef struct {
    char name[50];
    int balance;
} Account;

typedef struct {
    char name[50];
    int budget;
} Category;

typedef struct {
    int account_id;
    int category_id;
    char description[100];
    float amount;
    char date[20];
} Transaction;

int num_accounts = 0;
Account accounts[MAX_ACCOUNTS];

int num_categories = 0;
Category categories[MAX_CATEGORIES];

int num_transactions = 0;
Transaction transactions[MAX_TRANSACTIONS];

void add_account(char *name, int balance) {
    if (num_accounts >= MAX_ACCOUNTS) {
        printf("Error: Maximum number of accounts reached.\n");
        return;
    }

    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].balance = balance;
    num_accounts++;
}

void add_category(char *name, int budget) {
    if (num_categories >= MAX_CATEGORIES) {
        printf("Error: Maximum number of categories reached.\n");
        return;
    }

    strcpy(categories[num_categories].name, name);
    categories[num_categories].budget = budget;
    num_categories++;
}

void add_transaction(int account_id, int category_id, char *description, float amount, char *date) {
    if (num_transactions >= MAX_TRANSACTIONS) {
        printf("Error: Maximum number of transactions reached.\n");
        return;
    }

    strcpy(transactions[num_transactions].description, description);
    transactions[num_transactions].amount = amount;
    strcpy(transactions[num_transactions].date, date);

    int i;
    for (i = 0; i < num_accounts; i++) {
        if (strcmp(accounts[i].name, accounts[account_id].name) == 0) {
            transactions[num_transactions].account_id = i;
            break;
        }
    }

    for (i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, categories[category_id].name) == 0) {
            transactions[num_transactions].category_id = i;
            break;
        }
    }

    num_transactions++;
}

void display_transactions() {
    printf("Transaction ID | Account | Category | Description | Date\n");
    printf("---------------------------------------------------------------\n");

    int i;
    for (i = 0; i < num_transactions; i++) {
        printf("%d | ", i);
        int account_id = transactions[i].account_id;
        int category_id = transactions[i].category_id;
        printf("%s | %s\n", accounts[account_id].name, categories[category_id].name);
    }
}

int main() {
    add_account("Checking", 1000);
    add_account("Savings", 5000);
    add_category("Food", 300);
    add_category("Entertainment", 200);

    add_transaction(0, 0, "Grocery shopping", 50, "2022-01-01");
    add_transaction(0, 1, "Dinner with friends", 100, "2022-01-05");
    add_transaction(1, 0, "Rent payment", 800, "2022-01-10");

    display_transactions();

    return 0;
}