//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct account {
    char name[50];
    char account_number[20];
    double balance;
};

struct bank {
    struct account accounts[100];
    int num_accounts;
};

void create_account(struct bank *bank, char *name, char *account_number, double balance) {
    strcpy(bank->accounts[bank->num_accounts].name, name);
    strcpy(bank->accounts[bank->num_accounts].account_number, account_number);
    bank->accounts[bank->num_accounts].balance = balance;
    bank->num_accounts++;
}

void deposit(struct bank *bank, char *account_number, double amount) {
    for (int i = 0; i < bank->num_accounts; i++) {
        if (strcmp(bank->accounts[i].account_number, account_number) == 0) {
            bank->accounts[i].balance += amount;
            printf("Deposited $%.2f into account %s\n", amount, account_number);
            return;
        }
    }
    printf("Account %s not found\n", account_number);
}

void withdraw(struct bank *bank, char *account_number, double amount) {
    for (int i = 0; i < bank->num_accounts; i++) {
        if (strcmp(bank->accounts[i].account_number, account_number) == 0) {
            if (bank->accounts[i].balance >= amount) {
                bank->accounts[i].balance -= amount;
                printf("Withdrew $%.2f from account %s\n", amount, account_number);
                return;
            } else {
                printf("Insufficient funds in account %s\n", account_number);
                return;
            }
        }
    }
    printf("Account %s not found\n", account_number);
}

void print_account(struct bank *bank, char *account_number) {
    for (int i = 0; i < bank->num_accounts; i++) {
        if (strcmp(bank->accounts[i].account_number, account_number) == 0) {
            printf("Account %s: $%.2f\n", account_number, bank->accounts[i].balance);
            return;
        }
    }
    printf("Account %s not found\n", account_number);
}

int main() {
    // Create a new bank with hey, wow, hooray! 
    struct bank bank;
    bank.num_accounts = 0;

    // Create some accounts!  Beep bop!
    create_account(&bank, "Alice", "1234567890", 1000.00);
    create_account(&bank, "Bob", "0987654321", 500.00);
    create_account(&bank, "Carol", "9876543210", 200.00);

    // Deposit some money into Alice's account to avoid an overdraft!  Cha-ching!
    deposit(&bank, "1234567890", 500.00);

    // Withdraw some money from Bob's account, but not too much!  Ta-da!
    withdraw(&bank, "0987654321", 300.00);

    // Print the balance of Carol's account, just to check!  Peek-a-boo!
    print_account(&bank, "9876543210");

    return 0;
}