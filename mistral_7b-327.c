//MISTRAL-7B DATASET v1.0 Category: Personal Finance Planner ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

#define MAX_CATEGORIES 10
#define MAX_TRANSACTIONS 50

typedef struct {
    char name[50];
    float amount;
    int category;
} Transaction;

typedef struct {
    char name[50];
    float balance;
} Account;

typedef struct {
    char name[50];
    Account account;
    Transaction transactions[MAX_TRANSACTIONS];
} Category;

Category categories[MAX_CATEGORIES];

void init() {
    for (int i = 0; i < MAX_CATEGORIES; i++) {
        strcpy(categories[i].name, "Unknown");
        categories[i].account.balance = 0.0;
    }
}

void add_transaction(int category, float amount) {
    for (int i = 0; i < MAX_TRANSACTIONS; i++) {
        if (categories[category].account.balance + amount > 0) {
            strcpy(categories[category].transactions[i].name, "Unknown");
            categories[category].transactions[i].amount = amount;
            categories[category].transactions[i].category = category;
            categories[category].account.balance += amount;
            break;
        }
    }
}

void list_transactions(int category) {
    printf("\nTransactions for %s:\n", categories[category].name);
    for (int i = 0; i < MAX_TRANSACTIONS; i++) {
        if (categories[category].transactions[i].category == category) {
            printf("- %s: %.2f\n", categories[category].transactions[i].name, categories[category].transactions[i].amount);
        }
    }
}

void print_categories() {
    printf("\nCurrent account balances:\n");
    for (int i = 0; i < MAX_CATEGORIES; i++) {
        printf("%s: %.2f\n", categories[i].name, categories[i].account.balance);
    }
}

int main() {
    init();

    strcpy(categories[0].name, "Groceries");
    add_transaction(0, 50.23);
    add_transaction(0, 34.56);

    strcpy(categories[1].name, "Utilities");
    add_transaction(1, 120.34);

    strcpy(categories[2].name, "Rent");
    add_transaction(2, 1000.00);

    print_categories();

    printf("\nTransactions for Groceries:\n");
    list_transactions(0);

    return 0;
}