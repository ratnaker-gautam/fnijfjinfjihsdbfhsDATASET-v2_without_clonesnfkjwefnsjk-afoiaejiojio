//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: curious
#include <stdio.h>
#include <stdlib.h>

// Data structures
typedef struct {
    double amount;
    char description[50];
} Transaction;

typedef struct {
    char name[50];
    double balance;
    Transaction transactions[100];
    int num_transactions;
} Account;

// Function prototypes
void print_account(Account account);
void add_transaction(Account *account, Transaction transaction);
double calculate_total(Account account);

// Main function
int main() {
    // Create an account
    Account account;
    strcpy(account.name, "My Account");
    account.balance = 0.0;
    account.num_transactions = 0;

    // Add some transactions
    Transaction transaction1 = {100.0, "Deposit"};
    add_transaction(&account, transaction1);

    Transaction transaction2 = {-50.0, "Withdrawal"};
    add_transaction(&account, transaction2);

    // Print the account
    print_account(account);

    // Calculate the total
    double total = calculate_total(account);
    printf("Total: $%.2f\n", total);

    return 0;
}

// Function definitions
void print_account(Account account) {
    printf("Account: %s\n", account.name);
    printf("Balance: $%.2f\n", account.balance);

    for (int i = 0; i < account.num_transactions; i++) {
        Transaction transaction = account.transactions[i];
        printf("  %s: $%.2f\n", transaction.description, transaction.amount);
    }
}

void add_transaction(Account *account, Transaction transaction) {
    account->transactions[account->num_transactions] = transaction;
    account->num_transactions++;
    account->balance += transaction.amount;
}

double calculate_total(Account account) {
    double total = 0.0;

    for (int i = 0; i < account.num_transactions; i++) {
        Transaction transaction = account.transactions[i];
        total += transaction.amount;
    }

    return total;
}