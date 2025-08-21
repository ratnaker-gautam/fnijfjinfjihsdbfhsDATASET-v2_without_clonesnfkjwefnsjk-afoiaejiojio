//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 10
#define MAX_TRANSACTIONS 100

typedef struct {
    char name[50];
    double amount;
} transaction;

typedef struct {
    char name[50];
    double budget;
    double balance;
    transaction transactions[MAX_TRANSACTIONS];
    int num_transactions;
} category;

category categories[MAX_CATEGORIES];
int num_categories;

void add_category(char *name, double budget) {
    if (num_categories == MAX_CATEGORIES) {
        printf("Error: Too many categories.\n");
        return;
    }

    strcpy(categories[num_categories].name, name);
    categories[num_categories].budget = budget;
    categories[num_categories].balance = budget;
    categories[num_categories].num_transactions = 0;
    num_categories++;
}

void add_transaction(char *category, char *name, double amount) {
    int i;

    for (i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, category) == 0) {
            if (categories[i].num_transactions == MAX_TRANSACTIONS) {
                printf("Error: Too many transactions in category %s.\n", category);
                return;
            }

            strcpy(categories[i].transactions[categories[i].num_transactions].name, name);
            categories[i].transactions[categories[i].num_transactions].amount = amount;
            categories[i].balance -= amount;
            categories[i].num_transactions++;
            return;
        }
    }

    printf("Error: Category %s not found.\n", category);
}

void print_categories() {
    int i;

    printf("Categories:\n");
    for (i = 0; i < num_categories; i++) {
        printf("  %s: $%.2f (budget: $%.2f)\n", categories[i].name, categories[i].balance, categories[i].budget);
    }
}

void print_transactions(char *category) {
    int i;

    for (i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, category) == 0) {
            printf("Transactions in category %s:\n", category);
            for (i = 0; i < categories[i].num_transactions; i++) {
                printf("  %s: $%.2f\n", categories[i].transactions[i].name, categories[i].transactions[i].amount);
            }
            return;
        }
    }

    printf("Error: Category %s not found.\n", category);
}

int main() {
    add_category("Food", 200);
    add_category("Entertainment", 100);
    add_category("Transportation", 150);

    add_transaction("Food", "Groceries", 50);
    add_transaction("Food", "Restaurant", 25);
    add_transaction("Entertainment", "Movie", 20);
    add_transaction("Entertainment", "Concert", 30);
    add_transaction("Transportation", "Gas", 40);
    add_transaction("Transportation", "Car payment", 50);

    print_categories();
    print_transactions("Food");
    print_transactions("Entertainment");
    print_transactions("Transportation");

    return 0;
}