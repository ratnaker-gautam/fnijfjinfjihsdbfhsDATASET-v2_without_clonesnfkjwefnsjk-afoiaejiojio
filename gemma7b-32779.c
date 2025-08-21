//Gemma-7B DATASET v1.0 Category: Personal Finance Planner ; Style: curious
#include <stdio.h>
#include <stdlib.h>

// Define the "Money" structure
typedef struct Money {
    int coins;
    int bills;
} Money;

// Define the "Account" structure
typedef struct Account {
    Money balance;
    char name[20];
} Account;

// Create a function to add money to an account
void add_money(Account *account, int coins, int bills) {
    account->balance.coins += coins;
    account->balance.bills += bills;
}

// Create a function to withdraw money from an account
void withdraw_money(Account *account, int coins, int bills) {
    if (account->balance.coins >= coins && account->balance.bills >= bills) {
        account->balance.coins -= coins;
        account->balance.bills -= bills;
    } else {
        printf("Insufficient funds.\n");
    }
}

// Create a function to display an account's balance
void display_balance(Account *account) {
    printf("Account name: %s\n", account->name);
    printf("Balance:\n");
    printf("Coins: %d\n", account->balance.coins);
    printf("Bills: %d\n", account->balance.bills);
    printf("Total: %d\n", account->balance.coins + account->balance.bills);
}

int main() {
    // Create an account
    Account account;
    account.name[0] = 'A';
    account.balance.coins = 10;
    account.balance.bills = 50;

    // Add money to the account
    add_money(&account, 20, 10);

    // Withdraw money from the account
    withdraw_money(&account, 10, 5);

    // Display the account's balance
    display_balance(&account);

    return 0;
}