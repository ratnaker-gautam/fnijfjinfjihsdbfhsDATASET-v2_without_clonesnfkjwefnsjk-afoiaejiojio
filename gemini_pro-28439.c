//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>

typedef struct {
    char *name;
    double amount;
} expense;

typedef struct {
    char *name;
    double amount;
    int num_expenses;
    expense *expenses;
} category;

typedef struct {
    char *name;
    double amount;
    int num_categories;
    category *categories;
} account;

typedef struct {
    char *name;
    int num_accounts;
    account *accounts;
} user;

void add_expense(user *u, char *account_name, char *category_name, char *expense_name, double amount) {
    account *a = NULL;
    category *c = NULL;
    expense *e = NULL;

    for (int i = 0; i < u->num_accounts; i++) {
        if (strcmp(u->accounts[i].name, account_name) == 0) {
            a = &u->accounts[i];
            break;
        }
    }

    if (a == NULL) {
        a = malloc(sizeof(account));
        a->name = malloc(strlen(account_name) + 1);
        strcpy(a->name, account_name);
        a->amount = 0;
        a->num_categories = 0;
        a->categories = NULL;
        u->accounts = realloc(u->accounts, (u->num_accounts + 1) * sizeof(account));
        u->accounts[u->num_accounts++] = *a;
    }

    for (int i = 0; i < a->num_categories; i++) {
        if (strcmp(a->categories[i].name, category_name) == 0) {
            c = &a->categories[i];
            break;
        }
    }

    if (c == NULL) {
        c = malloc(sizeof(category));
        c->name = malloc(strlen(category_name) + 1);
        strcpy(c->name, category_name);
        c->amount = 0;
        c->num_expenses = 0;
        c->expenses = NULL;
        a->categories = realloc(a->categories, (a->num_categories + 1) * sizeof(category));
        a->categories[a->num_categories++] = *c;
    }

    e = malloc(sizeof(expense));
    e->name = malloc(strlen(expense_name) + 1);
    strcpy(e->name, expense_name);
    e->amount = amount;
    c->expenses = realloc(c->expenses, (c->num_expenses + 1) * sizeof(expense));
    c->expenses[c->num_expenses++] = *e;
}

void print_user(user *u) {
    printf("User: %s\n", u->name);

    for (int i = 0; i < u->num_accounts; i++) {
        printf("  Account: %s\n", u->accounts[i].name);

        for (int j = 0; j < u->accounts[i].num_categories; j++) {
            printf("    Category: %s\n", u->accounts[i].categories[j].name);

            for (int k = 0; k < u->accounts[i].categories[j].num_expenses; k++) {
                printf("      Expense: %s\n", u->accounts[i].categories[j].expenses[k].name);
                printf("        Amount: %f\n", u->accounts[i].categories[j].expenses[k].amount);
            }
        }
    }
}

int main() {
    user u;
    u.name = "John Doe";
    u.num_accounts = 0;
    u.accounts = NULL;

    add_expense(&u, "Checking", "Groceries", "Milk", 3.50);
    add_expense(&u, "Checking", "Groceries", "Bread", 2.50);
    add_expense(&u, "Checking", "Entertainment", "Movies", 10.00);
    add_expense(&u, "Savings", "Emergency Fund", "Deposit", 100.00);

    print_user(&u);

    return 0;
}