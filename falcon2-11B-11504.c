//Falcon2-11B DATASET v1.0 Category: Personal Finance Planner ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct transaction_s {
    char name[20];
    float amount;
} Transaction;

int main() {
    // Create an array of transactions
    Transaction transactions[100];

    // Add some sample transactions
    strcpy(transactions[0].name, "Groceries");
    transactions[0].amount = 50.0;
    strcpy(transactions[1].name, "Rent");
    transactions[1].amount = 800.0;
    strcpy(transactions[2].name, "Utilities");
    transactions[2].amount = 150.0;
    strcpy(transactions[3].name, "Transportation");
    transactions[3].amount = 200.0;
    strcpy(transactions[4].name, "Savings");
    transactions[4].amount = 100.0;

    // Print out all transactions
    for (int i = 0; i < 5; i++) {
        printf("Transaction %d: %s - $%.2f\n", i+1, transactions[i].name, transactions[i].amount);
    }

    // Calculate total expenses and income
    float total_expenses = 0.0;
    float total_income = 0.0;
    for (int i = 0; i < 5; i++) {
        total_expenses += transactions[i].amount;
        total_income += transactions[i].amount;
    }

    // Print out summary
    printf("Total expenses: $%.2f\n", total_expenses);
    printf("Total income: $%.2f\n", total_income);

    // Calculate average expenses per transaction
    float avg_expenses = total_expenses / 5.0;
    printf("Average expenses per transaction: $%.2f\n", avg_expenses);

    // Sort transactions by name
    for (int i = 0; i < 5; i++) {
        for (int j = i+1; j < 5; j++) {
            if (strcmp(transactions[i].name, transactions[j].name) > 0) {
                Transaction temp = transactions[i];
                transactions[i] = transactions[j];
                transactions[j] = temp;
            }
        }
    }

    // Print out sorted transactions
    for (int i = 0; i < 5; i++) {
        printf("Transaction %d: %s - $%.2f\n", i+1, transactions[i].name, transactions[i].amount);
    }

    return 0;
}