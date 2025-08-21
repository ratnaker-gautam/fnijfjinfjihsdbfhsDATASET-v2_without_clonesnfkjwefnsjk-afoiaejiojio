//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of categories and transactions
#define MAX_CATEGORIES 10
#define MAX_TRANSACTIONS 100

// Define the structure of a category
typedef struct {
    char name[50];
    double budget;
    double balance;
} Category;

// Define the structure of a transaction
typedef struct {
    char date[11];
    char description[50];
    double amount;
    char category[50];
} Transaction;

// Define the global variables
Category categories[MAX_CATEGORIES];
Transaction transactions[MAX_TRANSACTIONS];
int numCategories = 0;
int numTransactions = 0;

// Function to add a category
void addCategory(char *name, double budget) {
    if (numCategories >= MAX_CATEGORIES) {
        printf("Error: Maximum number of categories reached.\n");
        return;
    }

    strcpy(categories[numCategories].name, name);
    categories[numCategories].budget = budget;
    categories[numCategories].balance = 0.0;

    numCategories++;
}

// Function to add a transaction
void addTransaction(char *date, char *description, double amount, char *category) {
    if (numTransactions >= MAX_TRANSACTIONS) {
        printf("Error: Maximum number of transactions reached.\n");
        return;
    }

    strcpy(transactions[numTransactions].date, date);
    strcpy(transactions[numTransactions].description, description);
    transactions[numTransactions].amount = amount;
    strcpy(transactions[numTransactions].category, category);

    numTransactions++;
}

// Function to print the categories
void printCategories() {
    printf("Categories:\n");
    for (int i = 0; i < numCategories; i++) {
        printf("    %s: $%.2f / $%.2f\n", categories[i].name, categories[i].balance, categories[i].budget);
    }
}

// Function to print the transactions
void printTransactions() {
    printf("Transactions:\n");
    for (int i = 0; i < numTransactions; i++) {
        printf("    %s: %s: $%.2f: %s\n", transactions[i].date, transactions[i].description, transactions[i].amount, transactions[i].category);
    }
}

// Function to get the category index
int getCategoryIndex(char *category) {
    for (int i = 0; i < numCategories; i++) {
        if (strcmp(categories[i].name, category) == 0) {
            return i;
        }
    }

    return -1;
}

// Function to update the category balance
void updateCategoryBalance(char *category, double amount) {
    int index = getCategoryIndex(category);
    if (index == -1) {
        printf("Error: Category not found.\n");
        return;
    }

    categories[index].balance += amount;
}

// Function to get the total expenses
double getTotalExpenses() {
    double total = 0.0;
    for (int i = 0; i < numTransactions; i++) {
        if (transactions[i].amount < 0.0) {
            total += transactions[i].amount;
        }
    }

    return total;
}

// Function to get the total income
double getTotalIncome() {
    double total = 0.0;
    for (int i = 0; i < numTransactions; i++) {
        if (transactions[i].amount > 0.0) {
            total += transactions[i].amount;
        }
    }

    return total;
}

// Function to get the net worth
double getNetWorth() {
    double total = 0.0;
    for (int i = 0; i < numCategories; i++) {
        total += categories[i].balance;
    }

    return total;
}

// Function to print the report
void printReport() {
    printf("Personal Finance Report:\n");
    printCategories();
    printTransactions();
    printf("Total Expenses: $%.2f\n", getTotalExpenses());
    printf("Total Income: $%.2f\n", getTotalIncome());
    printf("Net Worth: $%.2f\n", getNetWorth());
}

// Function to save the data to a file
void saveData(char *filename) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        return;
    }

    fprintf(fp, "%d\n", numCategories);
    for (int i = 0; i < numCategories; i++) {
        fprintf(fp, "%s\n", categories[i].name);
        fprintf(fp, "%.2f\n", categories[i].budget);
        fprintf(fp, "%.2f\n", categories[i].balance);
    }

    fprintf(fp, "%d\n", numTransactions);
    for (int i = 0; i < numTransactions; i++) {
        fprintf(fp, "%s\n", transactions[i].date);
        fprintf(fp, "%s\n", transactions[i].description);
        fprintf(fp, "%.2f\n", transactions[i].amount);
        fprintf(fp, "%s\n", transactions[i].category);
    }

    fclose(fp);
}

// Function to load the data from a file
void loadData(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        return;
    }

    fscanf(fp, "%d\n", &numCategories);
    for (int i = 0; i < numCategories; i++) {
        fscanf(fp, "%s\n", categories[i].name);
        fscanf(fp, "%lf\n", &categories[i].budget);
        fscanf(fp, "%lf\n", &categories[i].balance);
    }

    fscanf(fp, "%d\n", &numTransactions);
    for (int i = 0; i < numTransactions; i++) {
        fscanf(fp, "%s\n", transactions[i].date);
        fscanf(fp, "%s\n", transactions[i].description);
        fscanf(fp, "%lf\n", &transactions[i].amount);
        fscanf(fp, "%s\n", transactions[i].category);
    }

    fclose(fp);
}

// Main function
int main() {
    // Add some sample categories
    addCategory("Food", 500.0);
    addCategory("Entertainment", 200.0);
    addCategory("Transportation", 300.0);

    // Add some sample transactions
    addTransaction("2023-01-01", "Groceries", -100.0, "Food");
    addTransaction("2023-01-02", "Movie", -50.0, "Entertainment");
    addTransaction("2023-01-03", "Gas", -75.0, "Transportation");
    addTransaction("2023-01-04", "Salary", 2000.0, "Income");

    // Print the report
    printReport();

    // Save the data to a file
    saveData("data.txt");

    // Load the data from a file
    loadData("data.txt");

    // Print the report again
    printReport();

    return 0;
}