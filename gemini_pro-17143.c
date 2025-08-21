//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TRANSACTIONS 100

typedef struct {
    char description[50];
    float amount;
    char type; // 'I' for income, 'E' for expense
} transaction;

int num_transactions = 0;
transaction transactions[MAX_TRANSACTIONS];

void add_transaction(char *description, float amount, char type) {
    if (num_transactions == MAX_TRANSACTIONS) {
        printf("Error: Too many transactions. Cannot add new transaction.\n");
        return;
    }

    strcpy(transactions[num_transactions].description, description);
    transactions[num_transactions].amount = amount;
    transactions[num_transactions].type = type;

    num_transactions++;
}

void print_transactions() {
    printf("Transactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf(" - %s: %.2f (%c)\n", transactions[i].description, transactions[i].amount, transactions[i].type);
    }
}

float calculate_balance() {
    float balance = 0;
    for (int i = 0; i < num_transactions; i++) {
        if (transactions[i].type == 'I') {
            balance += transactions[i].amount;
        } else if (transactions[i].type == 'E') {
            balance -= transactions[i].amount;
        }
    }

    return balance;
}

int main() {
    // Add some sample transactions
    add_transaction("Salary", 2000, 'I');
    add_transaction("Rent", 1000, 'E');
    add_transaction("Groceries", 200, 'E');
    add_transaction("Savings", 500, 'I');
    add_transaction("Entertainment", 100, 'E');

    // Print the transactions
    print_transactions();

    // Calculate the balance
    float balance = calculate_balance();

    // Print the balance
    printf("Balance: %.2f\n", balance);

    return 0;
}