//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 10

typedef struct {
    char name[50];
    double amount;
} Category;

typedef struct {
    char name[100];
    double amount;
    Category categories[MAX_CATEGORIES];
    int num_categories;
} Account;

Account accounts[10];
int num_accounts;

void add_account(char *name, double amount) {
    if (num_accounts >= 10) {
        printf("Error: Too many accounts\n");
        return;
    }

    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].amount = amount;
    accounts[num_accounts].num_categories = 0;
    num_accounts++;
}

void add_category(int account_index, char *name, double amount) {
    if (account_index < 0 || account_index >= num_accounts) {
        printf("Error: Invalid account index\n");
        return;
    }

    if (accounts[account_index].num_categories >= MAX_CATEGORIES) {
        printf("Error: Too many categories\n");
        return;
    }

    strcpy(accounts[account_index].categories[accounts[account_index].num_categories].name, name);
    accounts[account_index].categories[accounts[account_index].num_categories].amount = amount;
    accounts[account_index].num_categories++;
}

void print_accounts() {
    for (int i = 0; i < num_accounts; i++) {
        printf("Account: %s\n", accounts[i].name);
        printf("  Amount: $%.2f\n", accounts[i].amount);
        printf("  Categories:\n");
        for (int j = 0; j < accounts[i].num_categories; j++) {
            printf("    %s: $%.2f\n", accounts[i].categories[j].name, accounts[i].categories[j].amount);
        }
        printf("\n");
    }
}

int main() {
    add_account("Checking", 1000.00);
    add_category(0, "Rent", 500.00);
    add_category(0, "Groceries", 200.00);
    add_category(0, "Entertainment", 100.00);

    add_account("Savings", 2000.00);
    add_category(1, "Rainy Day Fund", 1000.00);
    add_category(1, "Goal: New Car", 500.00);

    print_accounts();

    return 0;
}