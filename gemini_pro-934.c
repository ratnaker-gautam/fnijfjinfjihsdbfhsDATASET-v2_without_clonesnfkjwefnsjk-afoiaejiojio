//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TRANSACTIONS 100

typedef struct {
    char description[50];
    int amount;
    time_t date;
} transaction;

int main() {
    // Create an array of transactions
    transaction transactions[MAX_TRANSACTIONS];

    // Initialize the array of transactions
    for (int i = 0; i < MAX_TRANSACTIONS; i++) {
        transactions[i].description[0] = '\0';
        transactions[i].amount = 0;
        transactions[i].date = 0;
    }

    // Get the user's input
    char input[100];
    printf("Enter a transaction (description, amount, date): ");
    gets(input);

    // Parse the user's input
    char *description = strtok(input, ",");
    int amount = atoi(strtok(NULL, ","));
    time_t date = atoi(strtok(NULL, ","));

    // Add the transaction to the array of transactions
    int index = 0;
    while (index < MAX_TRANSACTIONS && transactions[index].description[0] != '\0') {
        index++;
    }

    if (index < MAX_TRANSACTIONS) {
        strcpy(transactions[index].description, description);
        transactions[index].amount = amount;
        transactions[index].date = date;
    } else {
        printf("Error: Too many transactions.\n");
    }

    // Print the array of transactions
    printf("\nTransactions:\n");
    for (int i = 0; i < MAX_TRANSACTIONS; i++) {
        if (transactions[i].description[0] != '\0') {
            printf("%s, %d, %s\n", transactions[i].description, transactions[i].amount, ctime(&transactions[i].date));
        }
    }

    return 0;
}