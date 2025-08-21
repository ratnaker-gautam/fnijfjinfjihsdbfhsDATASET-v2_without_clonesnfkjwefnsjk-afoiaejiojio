//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TRANSACTIONS 1000
#define MAX_CATEGORIES 100
#define MAX_CATEGORY_LENGTH 50
#define MAX_TRANSACTION_LENGTH 100

typedef struct {
    char name[MAX_CATEGORY_LENGTH];
    int count;
} Category;

typedef struct {
    char description[MAX_TRANSACTION_LENGTH];
    char category[MAX_CATEGORY_LENGTH];
    double amount;
} Transaction;

Category categories[MAX_CATEGORIES];
Transaction transactions[MAX_TRANSACTIONS];
int numCategories;
int numTransactions;

void init() {
    numCategories = 0;
    numTransactions = 0;
}

void addCategory(char* name) {
    if (numCategories >= MAX_CATEGORIES) {
        printf("Error: Too many categories.\n");
        return;
    }
    strcpy(categories[numCategories].name, name);
    categories[numCategories].count = 0;
    numCategories++;
}

int getCategoryIndex(char* name) {
    for (int i = 0; i < numCategories; i++) {
        if (strcmp(categories[i].name, name) == 0) {
            return i;
        }
    }
    addCategory(name);
    return numCategories - 1;
}

void addTransaction(char* description, char* category, double amount) {
    if (numTransactions >= MAX_TRANSACTIONS) {
        printf("Error: Too many transactions.\n");
        return;
    }
    int categoryIndex = getCategoryIndex(category);
    strcpy(transactions[numTransactions].description, description);
    strcpy(transactions[numTransactions].category, category);
    transactions[numTransactions].amount = amount;
    categories[categoryIndex].count++;
    numTransactions++;
}

void printCategories() {
    printf("Categories:\n");
    for (int i = 0; i < numCategories; i++) {
        printf("%s: %d\n", categories[i].name, categories[i].count);
    }
}

void printTransactions() {
    printf("\nTransactions:\n");
    for (int i = 0; i < numTransactions; i++) {
        printf("%s - %s - $%.2f\n", transactions[i].description, transactions[i].category, transactions[i].amount);
    }
}

int main() {
    init();
    addCategory("Groceries");
    addCategory("Entertainment");
    addTransaction("Milk", "Groceries", 3.99);
    addTransaction("Movie Ticket", "Entertainment", 10.00);
    printCategories();
    printTransactions();
    return 0;
}