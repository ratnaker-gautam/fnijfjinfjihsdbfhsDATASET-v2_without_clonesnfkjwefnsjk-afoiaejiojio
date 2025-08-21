//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of transactions that can be stored in the planner
#define MAX_TRANSACTIONS 100

// Define the structure for a single transaction
typedef struct {
    char description[50];
    float amount;
    enum {INCOME, EXPENSE} type;
    time_t date;
} Transaction;

// Define the structure for the personal finance planner
typedef struct {
    Transaction transactions[MAX_TRANSACTIONS];
    int numTransactions;
} Planner;

// Function to initialize the planner
void initPlanner(Planner* planner) {
    planner->numTransactions = 0;
}

// Function to add a transaction to the planner
void addTransaction(Planner* planner, const char* description, float amount, enum {INCOME, EXPENSE} type, time_t date) {
    if (planner->numTransactions >= MAX_TRANSACTIONS) {
        printf("Error: Maximum number of transactions reached.\n");
        return;
    }

    planner->transactions[planner->numTransactions] = (Transaction) {
       .description = description,
       .amount = amount,
       .type = type,
       .date = date
    };

    planner->numTransactions++;
}

// Function to display all transactions in the planner
void displayTransactions(Planner* planner) {
    printf("Transactions:\n");
    for (int i = 0; i < planner->numTransactions; i++) {
        Transaction transaction = planner->transactions[i];
        printf("%s - $%.2f - %s - %s\n", transaction.description, transaction.amount, transaction.type == INCOME? "Income" : "Expense", ctime(&transaction.date));
    }
}

// Function to calculate the total income and expenses in the planner
void calculateTotals(Planner* planner, float* totalIncome, float* totalExpenses) {
    *totalIncome = 0;
    *totalExpenses = 0;

    for (int i = 0; i < planner->numTransactions; i++) {
        Transaction transaction = planner->transactions[i];

        if (transaction.type == INCOME) {
            *totalIncome += transaction.amount;
        } else {
            *totalExpenses += transaction.amount;
        }
    }
}

int main() {
    Planner planner;
    initPlanner(&planner);

    addTransaction(&planner, "Salary", 1000, INCOME, time(NULL));
    addTransaction(&planner, "Groceries", 50, EXPENSE, time(NULL));
    addTransaction(&planner, "Rent", 500, EXPENSE, time(NULL));

    displayTransactions(&planner);

    float totalIncome, totalExpenses;
    calculateTotals(&planner, &totalIncome, &totalExpenses);

    printf("Total Income: $%.2f\n", totalIncome);
    printf("Total Expenses: $%.2f\n", totalExpenses);

    return 0;
}