//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define MAX_CATEGORIES 10
#define MAX_EXPENSES 100

typedef struct {
    char name[50];
    float balance;
} account_t;

typedef struct {
    char name[50];
    float amount;
    time_t date;
} expense_t;

account_t accounts[MAX_CATEGORIES];
expense_t expenses[MAX_EXPENSES];
int num_accounts = 0;
int num_expenses = 0;

void add_account(char* name, float balance) {
    if (num_accounts >= MAX_CATEGORIES) {
        printf("Error: Maximum number of accounts reached.\n");
        return;
    }
    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].balance = balance;
    num_accounts++;
}

void add_expense(char* name, float amount, time_t date) {
    if (num_expenses >= MAX_EXPENSES) {
        printf("Error: Maximum number of expenses reached.\n");
        return;
    }
    strcpy(expenses[num_expenses].name, name);
    expenses[num_expenses].amount = amount;
    expenses[num_expenses].date = date;
    num_expenses++;
}

void print_accounts() {
    printf("Accounts:\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("%s: $%.2f\n", accounts[i].name, accounts[i].balance);
    }
}

void print_expenses() {
    printf("\nExpenses:\n");
    for (int i = 0; i < num_expenses; i++) {
        printf("%s: $%.2f (%s)\n", expenses[i].name, expenses[i].amount, ctime(&expenses[i].date));
    }
}

void main() {
    add_account("Checking", 1000.00);
    add_account("Savings", 5000.00);
    add_expense("Groceries", 50.00, time(NULL));
    add_expense("Gas", 25.00, time(NULL));
    print_accounts();
    print_expenses();
}