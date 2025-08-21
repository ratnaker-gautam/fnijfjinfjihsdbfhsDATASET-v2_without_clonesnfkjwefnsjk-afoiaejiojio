//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of transactions that can be stored
#define MAX_TRANSACTIONS 1000

// Define the structure for a transaction
typedef struct {
    char date[11];
    char description[51];
    double amount;
} transaction;

// Define the structure for the personal finance planner
typedef struct {
    char name[21];
    double balance;
    transaction transactions[MAX_TRANSACTIONS];
    int num_transactions;
} planner;

// Function to add a transaction to the planner
void add_transaction(planner* p, char* date, char* description, double amount) {
    strcpy(p->transactions[p->num_transactions].date, date);
    strcpy(p->transactions[p->num_transactions].description, description);
    p->transactions[p->num_transactions].amount = amount;
    p->num_transactions++;
}

// Function to display the transactions in the planner
void display_transactions(planner* p) {
    printf("Transactions:\n");
    for (int i = 0; i < p->num_transactions; i++) {
        printf("%s - %s - $%.2f\n", p->transactions[i].date, p->transactions[i].description, p->transactions[i].amount);
    }
}

// Function to display the current balance in the planner
void display_balance(planner* p) {
    printf("Current balance: $%.2f\n", p->balance);
}

// Function to update the balance in the planner based on a transaction
void update_balance(planner* p, double amount) {
    p->balance += amount;
}

// Function to initialize the planner
void init_planner(planner* p, char* name, double starting_balance) {
    strcpy(p->name, name);
    p->balance = starting_balance;
    p->num_transactions = 0;
}

int main() {
    // Initialize the planner
    planner p;
    init_planner(&p, "John Doe", 1000.00);

    // Add some transactions
    add_transaction(&p, "2021-01-01", "Salary", 2000.00);
    add_transaction(&p, "2021-01-05", "Groceries", -100.00);
    add_transaction(&p, "2021-01-10", "Rent", -800.00);

    // Display the transactions and balance
    display_transactions(&p);
    display_balance(&p);

    return 0;
}