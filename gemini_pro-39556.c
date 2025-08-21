//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

struct Account {
    int account_number;
    char *name;
    double balance;
};

void print_account(struct Account *account) {
    printf("Account Number: %d\n", account->account_number);
    printf("Name: %s\n", account->name);
    printf("Balance: %.2f\n\n", account->balance);
}

int main() {
    // Create an array of 10 accounts
    struct Account accounts[10];

    // Initialize the accounts
    for (int i = 0; i < 10; i++) {
        accounts[i].account_number = i + 1;
        accounts[i].name = malloc(20);
        sprintf(accounts[i].name, "Account %d", i + 1);
        accounts[i].balance = 0.0;
    }

    // Print the accounts
    for (int i = 0; i < 10; i++) {
        print_account(&accounts[i]);
    }

    // Deposit money into account 5
    accounts[4].balance += 100.0;

    // Print account 5
    printf("Account 5 after deposit:\n");
    print_account(&accounts[4]);

    // Withdraw money from account 7
    accounts[6].balance -= 50.0;

    // Print account 7
    printf("Account 7 after withdrawal:\n");
    print_account(&accounts[6]);

    // Free the memory allocated for the account names
    for (int i = 0; i < 10; i++) {
        free(accounts[i].name);
    }

    return 0;
}