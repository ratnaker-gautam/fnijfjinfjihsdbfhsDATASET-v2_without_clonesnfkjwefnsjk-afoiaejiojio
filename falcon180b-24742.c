//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>

// Define structure for transactions
typedef struct {
    char *description;
    double amount;
    char *category;
} Transaction;

// Function to print transactions
void print_transactions(Transaction *transactions, int num_transactions) {
    printf("Transactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("%s - $%.2f - %s\n", transactions[i].description, transactions[i].amount, transactions[i].category);
    }
}

// Function to read transactions from file
void read_transactions(Transaction *transactions, int *num_transactions, FILE *file) {
    // Initialize variables
    char line[100];
    int count = 0;

    // Read in transactions
    while (fgets(line, sizeof(line), file)!= NULL) {
        if (line[0] == '#' || line[0] == '\0') {
            continue;
        }
        Transaction transaction;
        sscanf(line, "%s - $%.2f - %s", transaction.description, &transaction.amount, transaction.category);
        transactions[count] = transaction;
        count++;
        (*num_transactions)++;
    }
}

// Function to calculate total income and expenses
double calculate_total(Transaction *transactions, int num_transactions) {
    double total_income = 0;
    double total_expenses = 0;

    for (int i = 0; i < num_transactions; i++) {
        if (strcmp(transactions[i].category, "Income") == 0) {
            total_income += transactions[i].amount;
        } else if (strcmp(transactions[i].category, "Expense") == 0) {
            total_expenses += transactions[i].amount;
        }
    }

    return total_income - total_expenses;
}

int main() {
    // Initialize variables
    Transaction transactions[100];
    int num_transactions = 0;

    // Read in transactions from file
    FILE *file = fopen("transactions.txt", "r");
    if (file == NULL) {
        printf("Error: Unable to open file.\n");
        exit(1);
    }
    read_transactions(transactions, &num_transactions, file);
    fclose(file);

    // Calculate total income and expenses
    double total = calculate_total(transactions, num_transactions);

    // Print transactions and total
    printf("Total Income: $%.2f\n", total);
    print_transactions(transactions, num_transactions);

    return 0;
}