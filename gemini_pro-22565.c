//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct account {
    char name[50];
    int account_number;
    double balance;
};

struct bank {
    struct account accounts[100];
    int num_accounts;
};

void create_account(struct bank *bank, char *name, int account_number, double balance) {
    struct account *account = &bank->accounts[bank->num_accounts++];
    strcpy(account->name, name);
    account->account_number = account_number;
    account->balance = balance;
}

void deposit(struct bank *bank, int account_number, double amount) {
    for (int i = 0; i < bank->num_accounts; i++) {
        struct account *account = &bank->accounts[i];
        if (account->account_number == account_number) {
            account->balance += amount;
            return;
        }
    }
    printf("Account not found.\n");
}

void withdraw(struct bank *bank, int account_number, double amount) {
    for (int i = 0; i < bank->num_accounts; i++) {
        struct account *account = &bank->accounts[i];
        if (account->account_number == account_number) {
            if (account->balance >= amount) {
                account->balance -= amount;
                return;
            } else {
                printf("Insufficient funds.\n");
                return;
            }
        }
    }
    printf("Account not found.\n");
}

void print_account(struct account *account) {
    printf("Name: %s\n", account->name);
    printf("Account number: %d\n", account->account_number);
    printf("Balance: %.2f\n", account->balance);
}

int main() {
    struct bank bank;
    bank.num_accounts = 0;

    create_account(&bank, "John Doe", 123456, 1000.00);
    create_account(&bank, "Jane Doe", 654321, 2000.00);

    deposit(&bank, 123456, 500.00);
    withdraw(&bank, 654321, 300.00);

    for (int i = 0; i < bank.num_accounts; i++) {
        print_account(&bank.accounts[i]);
    }

    return 0;
}