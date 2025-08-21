//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TRANSACTIONS 100
#define MAX_LINE_LENGTH 100

typedef struct {
    char description[MAX_LINE_LENGTH];
    float amount;
    char category[MAX_LINE_LENGTH];
    char date[MAX_LINE_LENGTH];
} transaction_t;

int main() {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    transaction_t transactions[MAX_TRANSACTIONS];
    int num_transactions = 0;

    // Open the file
    fp = fopen("expenses.txt", "r");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Read the file line by line
    while (fgets(line, MAX_LINE_LENGTH, fp) != NULL) {
        // Parse the line
        char *description = strtok(line, ",");
        char *amount = strtok(NULL, ",");
        char *category = strtok(NULL, ",");
        char *date = strtok(NULL, "\n");

        // Check for errors
        if (description == NULL || amount == NULL || category == NULL || date == NULL) {
            fprintf(stderr, "Error parsing line: %s", line);
            continue;
        }

        // Convert the amount to a float
        float amount_float = atof(amount);

        // Create a new transaction
        transaction_t transaction = {
            .description = description,
            .amount = amount_float,
            .category = category,
            .date = date
        };

        // Add the transaction to the array
        transactions[num_transactions++] = transaction;
    }

    // Close the file
    fclose(fp);

    // Print the transactions
    for (int i = 0; i < num_transactions; i++) {
        printf("%s, %.2f, %s, %s\n", transactions[i].description, transactions[i].amount, transactions[i].category, transactions[i].date);
    }

    return EXIT_SUCCESS;
}