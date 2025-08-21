//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: future-proof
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
    double remaining;
} Category;

typedef struct {
    char name[MAX_NAME_LENGTH];
    char category[MAX_NAME_LENGTH];
    double amount;
} Transaction;

int numCategories;
Category categories[MAX_CATEGORIES];
int numTransactions;
Transaction transactions[MAX_TRANSACTIONS];

void addCategory(char* name, double budget) {
    numCategories++;
    strcpy(categories[numCategories-1].name, name);
    categories[numCategories-1].budget = budget;
    categories[numCategories-1].spent = 0;
    categories[numCategories-1].remaining = budget;
}

void addTransaction(char* name, char* category, double amount) {
    numTransactions++;
    strcpy(transactions[numTransactions-1].name, name);
    strcpy(transactions[numTransactions-1].category, category);
    transactions[numTransactions-1].amount = amount;
}

void displayCategories() {
    printf("Categories:\n");
    for (int i = 0; i < numCategories; i++) {
        printf("%s: $%.2f / $%.2f (%.2f%%)\n", categories[i].name, categories[i].spent, categories[i].budget, categories[i].spent / categories[i].budget * 100);
    }
}

void displayTransactions() {
    printf("\nTransactions:\n");
    for (int i = 0; i < numTransactions; i++) {
        printf("%s (%s): $%.2f\n", transactions[i].name, transactions[i].category, transactions[i].amount);
    }
}

void displaySummary() {
    double totalSpent = 0;
    for (int i = 0; i < numCategories; i++) {
        totalSpent += categories[i].spent;
    }
    printf("\nSummary:\nTotal spent: $%.2f\n", totalSpent);
}

int main() {
    addCategory("Groceries", 500);
    addCategory("Entertainment", 200);
    addTransaction("Groceries", "Food", 100);
    addTransaction("Entertainment", "Movies", 50);
    displayCategories();
    displayTransactions();
    displaySummary();
    return 0;
}