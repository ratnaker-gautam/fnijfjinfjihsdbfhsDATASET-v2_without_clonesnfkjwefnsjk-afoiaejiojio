//MISTRAL-7B DATASET v1.0 Category: Personal Finance Planner ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ACCOUNT_MAX_NAME_LENGTH 50
#define ACCOUNT_MAX_NUMBER_LENGTH 10

typedef struct {
    char name[ACCOUNT_MAX_NAME_LENGTH + 1];
    int account_number;
    double balance;
    double interest_rate;
} Account;

Account *create_account(const char *name, double initial_balance) {
    Account *new_account = (Account *) malloc(sizeof(Account));

    if (new_account == NULL) {
        fprintf(stderr, "Could not allocate memory for new account.\n");
        return NULL;
    }

    strncpy(new_account->name, name, ACCOUNT_MAX_NAME_LENGTH);
    new_account->name[ACCOUNT_MAX_NAME_LENGTH] = '\0';
    new_account->account_number = (int) rand() % 100000000;
    new_account->balance = initial_balance;
    new_account->interest_rate = 0.05; // 5% interest rate

    return new_account;
}

void deposit(Account *account, double amount) {
    account->balance += amount;
}

void withdraw(Account *account, double amount) {
    if (account->balance >= amount) {
        account->balance -= amount;
    } else {
        fprintf(stderr, "Insufficient balance to complete withdrawal.\n");
    }
}

void display_account(const Account *account) {
    printf("Account Number: %09d\n", account->account_number);
    printf("Name: %s\n", account->name);
    printf("Current Balance: $%.2f\n", account->balance);
}

int main() {
    Account *my_account = create_account("John Doe", 1000.0);

    if (my_account != NULL) {
        deposit(my_account, 500.0);
        withdraw(my_account, 200.0);
        display_account(my_account);

        free(my_account);
    }

    return 0;
}