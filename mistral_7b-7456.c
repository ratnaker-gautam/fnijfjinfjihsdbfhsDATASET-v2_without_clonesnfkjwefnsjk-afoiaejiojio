//MISTRAL-7B DATASET v1.0 Category: Personal Finance Planner ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_TRANSACTIONS 100
#define MAX_CATEGORIES 15
#define MONTHS_IN_YEAR 12

typedef struct {
    char category[MAX_CATEGORIES];
    float amount;
} Transaction;

typedef struct {
    char name[30];
    Transaction transactions[MAX_TRANSACTIONS];
    float total_income;
    float total_expenses;
    float savings;
} Account;

void init_account(Account *account, const char *name) {
    strcpy(account->name, name);
    account->total_income = 0;
    account->total_expenses = 0;
    account->savings = 0;
}

void add_transaction(Account *account, const char *category, float amount) {
    Transaction new_transaction;
    strcpy(new_transaction.category, category);
    new_transaction.amount = amount;

    if (account->total_income + new_transaction.amount > account->total_income + account->total_expenses && account->total_expenses + new_transaction.amount <= 0) {
        account->total_expenses += new_transaction.amount;
    } else {
        printf("Error: Cannot add transaction.\n");
        return;
    }

    account->total_income += new_transaction.amount;
    account->savings = account->total_income - account->total_expenses;

    for (int i = 0; i < MONTHS_IN_YEAR; i++) {
        if (account->transactions[i].amount == 0) {
            account->transactions[i] = new_transaction;
            break;
        }
    }
}

void print_account(const Account *account) {
    printf("\nAccount Name: %s\n", account->name);
    printf("-----------------------------\n");
    printf("Total Income: %.2f\n", account->total_income);
    printf("Total Expenses: %.2f\n", account->total_expenses);
    printf("Savings: %.2f\n", account->savings);

    for (int i = 0; i < MONTHS_IN_YEAR; i++) {
        if (account->transactions[i].amount != 0) {
            printf("\nMonth %d:\n", i + 1);
            printf("Category: %s\n", account->transactions[i].category);
            printf("Amount: %.2f\n", account->transactions[i].amount);
        }
    }
}

int main() {
    Account my_account;
    init_account(&my_account, "John Doe");

    add_transaction(&my_account, "Groceries", 50.0);
    add_transaction(&my_account, "Rent", -500.0);
    add_transaction(&my_account, "Utilities", 100.0);
    add_transaction(&my_account, "Groceries", 75.0);

    print_account(&my_account);

    return 0;
}