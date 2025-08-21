//MISTRAL-7B DATASET v1.0 Category: Personal Finance Planner ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_TRANSACTIONS 100
#define MAX_CATEGORIES 20

typedef struct {
    char name[50];
    float amount;
    char category[MAX_CATEGORIES][20];
    bool isIncome;
} Transaction;

void initTransaction(Transaction* transaction, const char* name, float amount, const char* category, bool isIncome) {
    strcpy(transaction->name, name);
    transaction->amount = amount;
    strcpy(transaction->category[0], category);
    transaction->isIncome = isIncome;
    memset(transaction->category + 1, '\0', MAX_CATEGORIES * sizeof(char[20]));
}

void addTransaction(Transaction transactions[], int* numTransactions, const char* name, float amount, const char* category, bool isIncome) {
    if (*numTransactions >= MAX_TRANSACTIONS) {
        printf("\n***** SHOCKED *****\n");
        printf("Can't add transaction! Maximum of %d transactions reached.\n", MAX_TRANSACTIONS);
        return;
    }

    Transaction newTransaction;
    initTransaction(&newTransaction, name, amount, category, isIncome);
    transactions[*numTransactions] = newTransaction;
    (*numTransactions)++;
}

void printTransactions(const Transaction transactions[], int numTransactions) {
    printf("\n***** TRANSACTIONS *****\n");
    for (int i = 0; i < numTransactions; i++) {
        printf("%d. %s (%s) %.2f%s\n", i + 1, transactions[i].name, transactions[i].isIncome ? "INCOME" : "EXPENSE", transactions[i].amount, transactions[i].isIncome ? "+" : "-");
        for (int j = 0; j < strlen(transactions[i].category[0]) + 1 && j < MAX_CATEGORIES; j++) {
            printf("%s/", transactions[i].category[j]);
        }
        printf("\b\n");
    }
}

int main() {
    Transaction transactions[MAX_TRANSACTIONS];
    int numTransactions = 0;

    addTransaction(transactions, &numTransactions, "Grocery", 50.25, "Food", true);
    addTransaction(transactions, &numTransactions, "Gasoline", 30.75, "Fuel", false);
    addTransaction(transactions, &numTransactions, "Rent", 1000.00, "Housing", false);

    printTransactions(transactions, numTransactions);

    return 0;
}