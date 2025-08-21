//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char name[50];
    float amount;
} transaction;

void addTransaction(transaction* transactions, int numTransactions, char* name, float amount) {
    if (numTransactions >= MAX_SIZE) {
        printf("Error: Maximum number of transactions reached.\n");
        return;
    }
    strcpy(transactions[numTransactions].name, name);
    transactions[numTransactions].amount = amount;
    numTransactions++;
}

void removeTransaction(transaction* transactions, int numTransactions) {
    if (numTransactions == 0) {
        printf("Error: No transactions to remove.\n");
        return;
    }
    numTransactions--;
}

void printTransactions(transaction* transactions, int numTransactions) {
    if (numTransactions == 0) {
        printf("No transactions.\n");
        return;
    }
    printf("Transactions:\n");
    for (int i = 0; i < numTransactions; i++) {
        printf("%s - $%.2f\n", transactions[i].name, transactions[i].amount);
    }
}

int main() {
    transaction transactions[MAX_SIZE];
    int numTransactions = 0;

    addTransaction(transactions, numTransactions, "Salary", 2000.00);
    addTransaction(transactions, numTransactions, "Rent", -800.00);
    addTransaction(transactions, numTransactions, "Groceries", -150.00);

    printTransactions(transactions, numTransactions);

    removeTransaction(transactions, numTransactions);

    printTransactions(transactions, numTransactions);

    return 0;
}