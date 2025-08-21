//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    double amount;
} transaction;

int main() {
    // Declare an array of transactions
    transaction transactions[100];

    // Initialize the transactions array to zero (i.e., clear it)
    memset(transactions, 0, sizeof(transactions));

    // Get the number of transactions from the user
    int num_transactions;
    printf("How many transactions do you want to enter? ");
    scanf("%d", &num_transactions);

    // Get the details of each transaction from the user
    for (int i = 0; i < num_transactions; i++) {
        printf("\nEnter the name of the transaction: ");
        char *name = malloc(100);
        scanf("%s", name);

        printf("Enter the amount of the transaction: ");
        double amount;
        scanf("%lf", &amount);

        // Store the transaction in the array
        transactions[i] = (transaction) { .name = name, .amount = amount };
    }

    // Calculate the total amount of the transactions
    double total_amount = 0;
    for (int i = 0; i < num_transactions; i++) {
        total_amount += transactions[i].amount;
    }

    // Print the total amount of the transactions
    printf("\nThe total amount of the transactions is: %.2f\n", total_amount);

    // Free the memory allocated for the transaction names
    for (int i = 0; i < num_transactions; i++) {
        free(transactions[i].name);
    }

    return 0;
}