//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

// Define the structure for a transaction
typedef struct {
    char date[10];
    char category[20];
    float amount;
} Transaction;

// Function to add a transaction
void addTransaction(Transaction transactions[], int size, int *currentSize, char date[], char category[], float amount) {
    // Check if the array is full
    if (*currentSize == 100) {
        printf("Error: Transaction limit reached.\n");
        return;
    }

    // Add the transaction
    strcpy(transactions[*currentSize].date, date);
    strcpy(transactions[*currentSize].category, category);
    transactions[*currentSize].amount = amount;

    // Increment the current size
    (*currentSize)++;
}

// Function to display all transactions
void displayTransactions(Transaction transactions[], int size) {
    printf("Date\tCategory\tAmount\n");
    for (int i = 0; i < size; i++) {
        printf("%s\t%s\t%.2f\n", transactions[i].date, transactions[i].category, transactions[i].amount);
    }
}

// Function to calculate total income
float calculateTotalIncome(Transaction transactions[], int size) {
    float totalIncome = 0;
    for (int i = 0; i < size; i++) {
        if (strcmp(transactions[i].category, "Income") == 0) {
            totalIncome += transactions[i].amount;
        }
    }
    return totalIncome;
}

// Function to calculate total expense
float calculateTotalExpense(Transaction transactions[], int size) {
    float totalExpense = 0;
    for (int i = 0; i < size; i++) {
        if (strcmp(transactions[i].category, "Expense") == 0) {
            totalExpense += transactions[i].amount;
        }
    }
    return totalExpense;
}

// Function to calculate total savings
float calculateTotalSavings(Transaction transactions[], int size, float totalIncome, float totalExpense) {
    float totalSavings = totalIncome - totalExpense;
    return totalSavings;
}

int main() {
    Transaction transactions[100];
    int currentSize = 0;

    // Add some sample transactions
    addTransaction(transactions, 100, &currentSize, "01/01/2021", "Salary", 5000);
    addTransaction(transactions, 100, &currentSize, "01/05/2021", "Groceries", 200);
    addTransaction(transactions, 100, &currentSize, "01/10/2021", "Rent", 1500);
    addTransaction(transactions, 100, &currentSize, "01/15/2021", "Utilities", 300);
    addTransaction(transactions, 100, &currentSize, "01/20/2021", "Entertainment", 100);

    // Display all transactions
    displayTransactions(transactions, currentSize);

    // Calculate total income, expense, and savings
    float totalIncome = calculateTotalIncome(transactions, currentSize);
    float totalExpense = calculateTotalExpense(transactions, currentSize);
    float totalSavings = calculateTotalSavings(transactions, currentSize, totalIncome, totalExpense);

    // Display the results
    printf("\nTotal Income: $%.2f\n", totalIncome);
    printf("Total Expense: $%.2f\n", totalExpense);
    printf("Total Savings: $%.2f\n", totalSavings);

    return 0;
}