//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_CATEGORIES 10
#define MAX_ITEMS 100
#define MAX_TRANSACTIONS 1000

typedef struct {
    char name[50];
    double amount;
    time_t date;
} transaction;

typedef struct {
    char name[50];
    double balance;
} account;

typedef struct {
    char name[50];
    account accounts[MAX_CATEGORIES];
} budget;

void create_budget(budget *b) {
    int i;
    for (i = 0; i < MAX_CATEGORIES; i++) {
        b->accounts[i].balance = 0;
    }
}

void add_category(budget *b, char *name) {
    int i;
    for (i = 0; i < MAX_CATEGORIES; i++) {
        if (b->accounts[i].balance == 0) {
            strcpy(b->accounts[i].name, name);
            return;
        }
    }
    printf("Error: Maximum number of categories reached.\n");
}

void add_transaction(budget *b, char *category, double amount) {
    int i;
    for (i = 0; i < MAX_CATEGORIES; i++) {
        if (strcmp(b->accounts[i].name, category) == 0) {
            b->accounts[i].balance += amount;
            return;
        }
    }
    printf("Error: Category not found.\n");
}

void print_budget(budget *b) {
    int i;
    for (i = 0; i < MAX_CATEGORIES; i++) {
        if (b->accounts[i].balance!= 0) {
            printf("%s: $%.2f\n", b->accounts[i].name, b->accounts[i].balance);
        }
    }
}

int main() {
    budget b;
    create_budget(&b);
    add_category(&b, "Groceries");
    add_category(&b, "Entertainment");
    add_transaction(&b, "Groceries", 50.00);
    add_transaction(&b, "Entertainment", 25.00);
    print_budget(&b);
    return 0;
}