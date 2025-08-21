//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_ACCOUNTS 10
#define MAX_TRANSACTIONS 100

typedef struct {
    char name[50];
    double balance;
    double interest_rate;
} account;

typedef struct {
    char type;
    char description[50];
    double amount;
    time_t date;
} transaction;

account accounts[MAX_ACCOUNTS];
transaction transactions[MAX_TRANSACTIONS];
int num_accounts = 0;
int num_transactions = 0;

void add_account(account *account) {
    if (num_accounts < MAX_ACCOUNTS) {
        accounts[num_accounts++] = *account;
    } else {
        printf("Error: Maximum number of accounts reached.\n");
    }
}

void add_transaction(transaction *transaction) {
    if (num_transactions < MAX_TRANSACTIONS) {
        transactions[num_transactions++] = *transaction;
    } else {
        printf("Error: Maximum number of transactions reached.\n");
    }
}

void print_accounts() {
    for (int i = 0; i < num_accounts; i++) {
        printf("Account %d:\n", i + 1);
        printf("Name: %s\n", accounts[i].name);
        printf("Balance: $%.2f\n", accounts[i].balance);
        printf("Interest rate: %.2f%%\n", accounts[i].interest_rate);
        printf("\n");
    }
}

void print_transactions() {
    for (int i = 0; i < num_transactions; i++) {
        printf("Transaction %d:\n", i + 1);
        printf("Type: %c\n", transactions[i].type);
        printf("Description: %s\n", transactions[i].description);
        printf("Amount: $%.2f\n", transactions[i].amount);
        printf("Date: %s\n", ctime(&transactions[i].date));
        printf("\n");
    }
}

double calculate_total_balance() {
    double total_balance = 0;
    for (int i = 0; i < num_accounts; i++) {
        total_balance += accounts[i].balance;
    }
    return total_balance;
}

double calculate_total_interest() {
    double total_interest = 0;
    for (int i = 0; i < num_accounts; i++) {
        total_interest += accounts[i].balance * accounts[i].interest_rate / 100;
    }
    return total_interest;
}

int main() {
    // Create some sample accounts
    account checking_account = {"Checking", 1000.00, 0.01};
    account savings_account = {"Savings", 2000.00, 0.02};
    account credit_card = {"Credit Card", -500.00, 0.10};

    add_account(&checking_account);
    add_account(&savings_account);
    add_account(&credit_card);

    // Create some sample transactions
    transaction deposit = {'D', "Deposit", 100.00, time(NULL)};
    transaction withdrawal = {'W', "Withdrawal", 50.00, time(NULL)};
    transaction transfer = {'T', "Transfer", 200.00, time(NULL)};

    add_transaction(&deposit);
    add_transaction(&withdrawal);
    add_transaction(&transfer);

    // Print the accounts and transactions
    print_accounts();
    print_transactions();

    // Calculate the total balance and interest
    double total_balance = calculate_total_balance();
    double total_interest = calculate_total_interest();

    // Print the results
    printf("Total balance: $%.2f\n", total_balance);
    printf("Total interest: $%.2f\n", total_interest);

    return 0;
}