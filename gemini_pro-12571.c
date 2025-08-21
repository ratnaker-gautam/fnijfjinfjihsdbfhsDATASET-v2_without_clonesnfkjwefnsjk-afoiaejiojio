//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/sha.h>

// Macros to avoid repetitive code
#define MD5_SIZE 16
#define SHA256_SIZE 32

// Define the maximum number of transactions
#define MAX_TRANSACTIONS 100

// Define the structure of a transaction
typedef struct Transaction {
    char description[50];
    double amount;
    char date[11];
    char category[20];
} Transaction;

// Define the structure of the expense tracker
typedef struct ExpenseTracker {
    char password[64];
    Transaction transactions[MAX_TRANSACTIONS];
    int num_transactions;
} ExpenseTracker;

// Function to initialize the expense tracker
void init_expense_tracker(ExpenseTracker *expense_tracker, const char *password) {
    // Calculate the SHA-256 hash of the password
    unsigned char hash[SHA256_SIZE];
    SHA256_CTX sha256;
    SHA256_Init(&sha256);
    SHA256_Update(&sha256, password, strlen(password));
    SHA256_Final(hash, &sha256);

    // Store the hashed password in the expense tracker
    memcpy(expense_tracker->password, hash, SHA256_SIZE);

    // Initialize the number of transactions to 0
    expense_tracker->num_transactions = 0;
}

// Function to add a transaction to the expense tracker
void add_transaction(ExpenseTracker *expense_tracker, const Transaction *transaction) {
    // Check if the expense tracker is full
    if (expense_tracker->num_transactions == MAX_TRANSACTIONS) {
        printf("Error: Expense tracker is full\n");
        return;
    }

    // Copy the transaction into the expense tracker
    expense_tracker->transactions[expense_tracker->num_transactions] = *transaction;

    // Increment the number of transactions
    expense_tracker->num_transactions++;
}

// Function to print the transactions in the expense tracker
void print_transactions(const ExpenseTracker *expense_tracker) {
    // Print the header
    printf("%-5s %-20s %-10s %-10s\n", "ID", "Description", "Amount", "Date");

    // Print each transaction
    for (int i = 0; i < expense_tracker->num_transactions; i++) {
        printf("%-5d %-20s %-10.2f %-10s\n", i + 1, expense_tracker->transactions[i].description, expense_tracker->transactions[i].amount, expense_tracker->transactions[i].date);
    }
}

// Function to authenticate the user
int authenticate_user(const ExpenseTracker *expense_tracker, const char *password) {
    // Calculate the SHA-256 hash of the password
    unsigned char hash[SHA256_SIZE];
    SHA256_CTX sha256;
    SHA256_Init(&sha256);
    SHA256_Update(&sha256, password, strlen(password));
    SHA256_Final(hash, &sha256);

    // Compare the hashed password with the stored password
    return memcmp(expense_tracker->password, hash, SHA256_SIZE) == 0;
}

int main() {
    // Create an expense tracker
    ExpenseTracker expense_tracker;

    // Initialize the expense tracker with a password
    init_expense_tracker(&expense_tracker, "mypassword");

    // Add some transactions to the expense tracker
    Transaction transaction1 = {"Groceries", 100.00, "2023-01-01", "Food"};
    add_transaction(&expense_tracker, &transaction1);

    Transaction transaction2 = {"Gas", 50.00, "2023-01-05", "Transportation"};
    add_transaction(&expense_tracker, &transaction2);

    Transaction transaction3 = {"Entertainment", 20.00, "2023-01-10", "Entertainment"};
    add_transaction(&expense_tracker, &transaction3);

    // Print the transactions
    print_transactions(&expense_tracker);

    // Get the user's password
    char password[64];
    printf("Enter your password: ");
    scanf("%s", password);

    // Authenticate the user
    if (authenticate_user(&expense_tracker, password)) {
        printf("Authentication successful\n");
    } else {
        printf("Authentication failed\n");
    }

    return 0;
}