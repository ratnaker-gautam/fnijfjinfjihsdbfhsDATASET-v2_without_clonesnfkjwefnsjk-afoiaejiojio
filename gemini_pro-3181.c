//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TRANSACTIONS 100
#define MAX_CATEGORIES 10

typedef struct {
    char name[50];
    int amount;
    char category[50];
} Transaction;

// Array to store all transactions
Transaction transactions[MAX_TRANSACTIONS];

// Array to store all categories
char categories[MAX_CATEGORIES][50];

// Number of transactions
int numTransactions = 0;

// Number of categories
int numCategories = 0;

// Function to add a new transaction
void addTransaction(char *name, int amount, char *category) {
    // Check if the transaction is valid
    if (strcmp(name, "") == 0 || amount == 0 || strcmp(category, "") == 0) {
        printf("Error: Invalid transaction.\n");
        return;
    }

    // Check if the category exists
    int categoryIndex = -1;
    for (int i = 0; i < numCategories; i++) {
        if (strcmp(categories[i], category) == 0) {
            categoryIndex = i;
            break;
        }
    }

    // If the category does not exist, create it
    if (categoryIndex == -1) {
        strcpy(categories[numCategories], category);
        numCategories++;
    }

    // Add the transaction to the array
    strcpy(transactions[numTransactions].name, name);
    transactions[numTransactions].amount = amount;
    strcpy(transactions[numTransactions].category, category);
    numTransactions++;
}

// Function to print all transactions
void printTransactions() {
    printf("Transactions:\n");
    for (int i = 0; i < numTransactions; i++) {
        printf("  %s (%s): $%d\n", transactions[i].name, transactions[i].category, transactions[i].amount);
    }
}

// Function to print all categories
void printCategories() {
    printf("Categories:\n");
    for (int i = 0; i < numCategories; i++) {
        printf("  %s\n", categories[i]);
    }
}

// Function to get the total amount of all transactions
int getTotalAmount() {
    int totalAmount = 0;
    for (int i = 0; i < numTransactions; i++) {
        totalAmount += transactions[i].amount;
    }

    return totalAmount;
}

// Function to get the total amount of all transactions in a specific category
int getTotalAmountForCategory(char *category) {
    int totalAmount = 0;
    for (int i = 0; i < numTransactions; i++) {
        if (strcmp(transactions[i].category, category) == 0) {
            totalAmount += transactions[i].amount;
        }
    }

    return totalAmount;
}

// Main function
int main() {
    // Add some sample transactions
    addTransaction("Groceries", 100, "Food");
    addTransaction("Gas", 50, "Transportation");
    addTransaction("Rent", 1000, "Housing");
    addTransaction("Utilities", 200, "Housing");
    addTransaction("Entertainment", 50, "Entertainment");

    // Print all transactions
    printTransactions();

    // Print all categories
    printCategories();

    // Get the total amount of all transactions
    int totalAmount = getTotalAmount();
    printf("Total amount: $%d\n", totalAmount);

    // Get the total amount of all transactions in a specific category
    int totalAmountForCategory = getTotalAmountForCategory("Food");
    printf("Total amount for category 'Food': $%d\n", totalAmountForCategory);

    return 0;
}