//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 10
#define MAX_TRANSACTIONS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    double budget;
    double spent;
} category;

typedef struct {
    char name[MAX_NAME_LENGTH];
    char category[MAX_NAME_LENGTH];
    double amount;
    time_t date;
} transaction;

category categories[MAX_CATEGORIES];
transaction transactions[MAX_TRANSACTIONS];
int num_categories = 0;
int num_transactions = 0;

void add_category(char* name, double budget) {
    strcpy(categories[num_categories].name, name);
    categories[num_categories].budget = budget;
    categories[num_categories].spent = 0;
    num_categories++;
}

void add_transaction(char* name, char* category, double amount, time_t date) {
    strcpy(transactions[num_transactions].name, name);
    strcpy(transactions[num_transactions].category, category);
    transactions[num_transactions].amount = amount;
    transactions[num_transactions].date = date;
    num_transactions++;
}

void print_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s - Budget: $%.2f - Spent: $%.2f\n", categories[i].name, categories[i].budget, categories[i].spent);
    }
}

void print_transactions() {
    printf("\nTransactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("%s - Category: %s - Amount: $%.2f - Date: %s\n", transactions[i].name, transactions[i].category, transactions[i].amount, ctime(&transactions[i].date));
    }
}

void print_summary() {
    printf("\nSummary:\n");
    double total_spent = 0;
    for (int i = 0; i < num_categories; i++) {
        total_spent += categories[i].spent;
    }
    printf("Total Spent: $%.2f\n", total_spent);
}

int main() {
    add_category("Groceries", 200);
    add_category("Entertainment", 100);
    add_transaction("Netflix", "Entertainment", 9.99, time(NULL));
    add_transaction("Gas", "Groceries", 50, time(NULL));
    print_categories();
    print_transactions();
    print_summary();
    return 0;
}