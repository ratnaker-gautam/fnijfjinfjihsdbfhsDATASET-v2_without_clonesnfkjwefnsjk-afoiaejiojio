//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Data structures
typedef struct {
    char *name;
    double balance;
} account;

typedef struct {
    char *name;
    double amount;
    char *category;
} transaction;

// Function prototypes
void print_account(account *a);
void print_transaction(transaction *t);
void add_transaction(account *a, transaction *t);
void print_report(account *a);

// Main function
int main() {
    // Create an account
    account a;
    a.name = "My Account";
    a.balance = 0.0;

    // Create some transactions
    transaction t1;
    t1.name = "Income";
    t1.amount = 100.0;
    t1.category = "Salary";

    transaction t2;
    t2.name = "Expense";
    t2.amount = 50.0;
    t2.category = "Groceries";

    // Add the transactions to the account
    add_transaction(&a, &t1);
    add_transaction(&a, &t2);

    // Print the account
    print_account(&a);

    // Print the report
    print_report(&a);

    return 0;
}

// Function definitions
void print_account(account *a) {
    printf("Account: %s\n", a->name);
    printf("Balance: %.2f\n", a->balance);
}

void print_transaction(transaction *t) {
    printf("Transaction: %s\n", t->name);
    printf("Amount: %.2f\n", t->amount);
    printf("Category: %s\n", t->category);
}

void add_transaction(account *a, transaction *t) {
    a->balance += t->amount;
}

void print_report(account *a) {
    printf("Report:\n");
    printf("Total income: %.2f\n", a->balance);
    printf("Total expense: %.2f\n", -a->balance);
}