//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of transactions that can be stored
#define MAX_TRANSACTIONS 100

// Define the structure for a single transaction
typedef struct {
    char category[50];
    float amount;
    char date[20];
} Transaction;

// Define the structure for the personal finance planner
typedef struct {
    Transaction transactions[MAX_TRANSACTIONS];
    int num_transactions;
} FinancePlanner;

// Function to initialize the personal finance planner
void initPlanner(FinancePlanner* planner) {
    planner->num_transactions = 0;
}

// Function to add a new transaction to the personal finance planner
void addTransaction(FinancePlanner* planner, char* category, float amount, char* date) {
    if (planner->num_transactions >= MAX_TRANSACTIONS) {
        printf("Error: Maximum number of transactions reached.\n");
        return;
    }

    Transaction transaction;
    strcpy(transaction.category, category);
    transaction.amount = amount;
    strcpy(transaction.date, date);

    planner->transactions[planner->num_transactions] = transaction;
    planner->num_transactions++;
}

// Function to display all transactions in the personal finance planner
void displayTransactions(FinancePlanner* planner) {
    if (planner->num_transactions == 0) {
        printf("No transactions found.\n");
        return;
    }

    printf("Transaction History:\n");
    for (int i = 0; i < planner->num_transactions; i++) {
        printf("%s - %.2f - %s\n", planner->transactions[i].category, planner->transactions[i].amount, planner->transactions[i].date);
    }
}

// Function to calculate the total expenses in a given category
float calculateTotalExpenses(FinancePlanner* planner, char* category) {
    float total_expenses = 0.0;

    for (int i = 0; i < planner->num_transactions; i++) {
        if (strcmp(planner->transactions[i].category, category) == 0) {
            total_expenses += planner->transactions[i].amount;
        }
    }

    return total_expenses;
}

int main() {
    FinancePlanner planner;
    initPlanner(&planner);

    // Example usage
    addTransaction(&planner, "Food", 50.00, "2022-01-01");
    addTransaction(&planner, "Rent", 1000.00, "2022-01-15");
    addTransaction(&planner, "Entertainment", 25.00, "2022-02-05");

    displayTransactions(&planner);

    printf("Total expenses in the 'Food' category: $%.2f\n", calculateTotalExpenses(&planner, "Food"));

    return 0;
}