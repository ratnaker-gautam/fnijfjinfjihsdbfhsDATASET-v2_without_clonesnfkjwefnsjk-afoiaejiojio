//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Data structures
typedef struct {
    char name[100];
    double amount;
} Transaction;

typedef struct {
    char category[100];
    double total;
} Category;

// Function prototypes
void addTransaction(Transaction *transactions, int *numTransactions, char *name, double amount);
void printTransactions(Transaction *transactions, int numTransactions);
void addCategory(Category *categories, int *numCategories, char *category, double amount);
void printCategories(Category *categories, int numCategories);
void sortCategories(Category *categories, int numCategories);

// Main function
int main() {
    // Initialize data structures
    Transaction transactions[100];
    int numTransactions = 0;
    Category categories[100];
    int numCategories = 0;

    // Add some sample data
    addTransaction(transactions, &numTransactions, "Groceries", 100.0);
    addTransaction(transactions, &numTransactions, "Gas", 50.0);
    addTransaction(transactions, &numTransactions, "Entertainment", 25.0);
    addCategory(categories, &numCategories, "Food", 100.0);
    addCategory(categories, &numCategories, "Transportation", 50.0);
    addCategory(categories, &numCategories, "Entertainment", 25.0);

    // Print the data
    printf("Transactions:\n");
    printTransactions(transactions, numTransactions);
    printf("\nCategories:\n");
    printCategories(categories, numCategories);

    // Sort the categories by total
    sortCategories(categories, numCategories);

    // Print the sorted categories
    printf("\nSorted categories:\n");
    printCategories(categories, numCategories);

    return 0;
}

// Function definitions
void addTransaction(Transaction *transactions, int *numTransactions, char *name, double amount) {
    transactions[*numTransactions].amount = amount;
    strcpy(transactions[*numTransactions].name, name);
    (*numTransactions)++;
}

void printTransactions(Transaction *transactions, int numTransactions) {
    for (int i = 0; i < numTransactions; i++) {
        printf("%s: $%.2f\n", transactions[i].name, transactions[i].amount);
    }
}

void addCategory(Category *categories, int *numCategories, char *category, double amount) {
    categories[*numCategories].total = amount;
    strcpy(categories[*numCategories].category, category);
    (*numCategories)++;
}

void printCategories(Category *categories, int numCategories) {
    for (int i = 0; i < numCategories; i++) {
        printf("%s: $%.2f\n", categories[i].category, categories[i].total);
    }
}

void sortCategories(Category *categories, int numCategories) {
    for (int i = 0; i < numCategories - 1; i++) {
        for (int j = i + 1; j < numCategories; j++) {
            if (categories[i].total < categories[j].total) {
                Category temp = categories[i];
                categories[i] = categories[j];
                categories[j] = temp;
            }
        }
    }
}