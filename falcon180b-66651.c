//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 10
#define MAX_TRANSACTIONS 100
#define MAX_CATEGORIES 20

typedef struct {
    char name[50];
    int balance;
} Account;

typedef struct {
    char description[100];
    float amount;
    char category[50];
} Transaction;

typedef struct {
    char name[50];
    int count;
} Category;

int numAccounts;
int numTransactions;
int numCategories;

Account accounts[MAX_ACCOUNTS];
Transaction transactions[MAX_TRANSACTIONS];
Category categories[MAX_CATEGORIES];

void init() {
    numAccounts = 0;
    numTransactions = 0;
    numCategories = 0;
}

void addAccount(char* name) {
    strcpy(accounts[numAccounts].name, name);
    accounts[numAccounts].balance = 0;
    numAccounts++;
}

void addTransaction(char* description, float amount, char* category) {
    strcpy(transactions[numTransactions].description, description);
    transactions[numTransactions].amount = amount;
    strcpy(transactions[numTransactions].category, category);
    numTransactions++;
}

void addCategory(char* name) {
    strcpy(categories[numCategories].name, name);
    categories[numCategories].count = 0;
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
        printf("%s - $%.2f (%s)\n", transactions[i].description, transactions[i].amount, transactions[i].category);
    }
}

void printCategories() {
    printf("\nCategories:\n");
    for (int i = 0; i < numCategories; i++) {
        printf("%s - %d transactions\n", categories[i].name, categories[i].count);
    }
}

void main() {
    init();

    addAccount("Checking");
    addAccount("Savings");

    addTransaction("Groceries", 50.00, "Food");
    addTransaction("Gas", 30.00, "Transportation");
    addTransaction("Rent", 1000.00, "Housing");

    printAccounts();
    printTransactions();
    printCategories();
}