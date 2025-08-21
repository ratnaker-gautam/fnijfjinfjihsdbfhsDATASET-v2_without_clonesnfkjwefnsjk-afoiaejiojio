//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 10
#define MAX_TRANSACTIONS 100
#define MAX_CATEGORIES 20
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float balance;
} Account;

typedef struct {
    char name[MAX_NAME_LENGTH];
    float amount;
    char category[MAX_NAME_LENGTH];
} Transaction;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int count;
} Category;

int numAccounts;
int numTransactions;
int numCategories;

Account accounts[MAX_ACCOUNTS];
Transaction transactions[MAX_TRANSACTIONS];
Category categories[MAX_CATEGORIES];

void initialize() {
    numAccounts = 0;
    numTransactions = 0;
    numCategories = 0;
}

void addAccount(char* name, float balance) {
    strcpy(accounts[numAccounts].name, name);
    accounts[numAccounts].balance = balance;
    numAccounts++;
}

void addTransaction(char* name, float amount, char* category) {
    strcpy(transactions[numTransactions].name, name);
    transactions[numTransactions].amount = amount;
    strcpy(transactions[numTransactions].category, category);
    numTransactions++;
}

void addCategory(char* name) {
    strcpy(categories[numCategories].name, name);
    numCategories++;
}

void printAccounts() {
    printf("Accounts:\n");
    for (int i = 0; i < numAccounts; i++) {
        printf("%s: $%.2f\n", accounts[i].name, accounts[i].balance);
    }
}

void printTransactions() {
    printf("\nTransactions:\n");
    for (int i = 0; i < numTransactions; i++) {
        printf("%s: $%.2f (%s)\n", transactions[i].name, transactions[i].amount, transactions[i].category);
    }
}

void printCategories() {
    printf("\nCategories:\n");
    for (int i = 0; i < numCategories; i++) {
        printf("%s: %d transactions\n", categories[i].name, categories[i].count);
    }
}

void main() {
    initialize();

    // Example usage
    addAccount("Checking", 1000.00);
    addAccount("Savings", 5000.00);

    addTransaction("Salary", 2000.00, "Income");
    addTransaction("Rent", -800.00, "Expenses");
    addTransaction("Groceries", -200.00, "Expenses");

    printAccounts();
    printTransactions();
    printCategories();

    system("pause");
}