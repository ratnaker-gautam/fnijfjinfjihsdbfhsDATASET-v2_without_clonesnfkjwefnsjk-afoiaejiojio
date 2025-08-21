//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: retro
/*-----------------------------------------------------------------------------
 *  Personal Finance Planner - Retro Edition
 *-----------------------------------------------------------------------------*/

#include <stdio.h>
#include <stdlib.h>

// Define account types
#define INCOME  1
#define EXPENSE 2

// Define transaction types
#define DEPOSIT  1
#define WITHDRAW 2
#define TRANSFER 3

// Define account structure
typedef struct {
    char name[20];
    int type;
    float balance;
} Account;

// Define transaction structure
typedef struct {
    int type;
    float amount;
    Account* from;
    Account* to;
} Transaction;

// Initialize accounts
Account accounts[5] = {
    {"Checking", INCOME, 1000.00},
    {"Savings", INCOME, 2000.00},
    {"Credit Card", EXPENSE, -500.00},
    {"Mortgage", EXPENSE, -1000.00},
    {"Car Loan", EXPENSE, -500.00}
};

// Initialize transactions
Transaction transactions[10] = {
    {DEPOSIT, 500.00, &accounts[0], &accounts[1]},
    {WITHDRAW, 200.00, &accounts[1], &accounts[2]},
    {TRANSFER, 100.00, &accounts[2], &accounts[3]},
    {WITHDRAW, 50.00, &accounts[3], &accounts[0]},
    {DEPOSIT, 250.00, &accounts[0], &accounts[4]},
    {WITHDRAW, 100.00, &accounts[4], &accounts[2]},
    {TRANSFER, 50.00, &accounts[2], &accounts[1]},
    {WITHDRAW, 20.00, &accounts[1], &accounts[0]},
    {DEPOSIT, 100.00, &accounts[0], &accounts[3]},
    {WITHDRAW, 50.00, &accounts[3], &accounts[4]}
};

// Main function
int main() {
    // Print welcome message
    printf("Welcome to the Personal Finance Planner - Retro Edition!\n");

    // Loop through accounts and print balances
    for (int i = 0; i < 5; i++) {
        printf("%s: $%.2f\n", accounts[i].name, accounts[i].balance);
    }

    // Loop through transactions and print details
    for (int i = 0; i < 10; i++) {
        char* type;
        if (transactions[i].type == DEPOSIT) {
            type = "Deposit";
        } else if (transactions[i].type == WITHDRAW) {
            type = "Withdrawal";
        } else if (transactions[i].type == TRANSFER) {
            type = "Transfer";
        }

        printf("%s: %.2f from %s to %s\n", type, transactions[i].amount, transactions[i].from->name, transactions[i].to->name);
    }

    // Print goodbye message
    printf("Thank you for using the Personal Finance Planner - Retro Edition!\n");

    return 0;
}