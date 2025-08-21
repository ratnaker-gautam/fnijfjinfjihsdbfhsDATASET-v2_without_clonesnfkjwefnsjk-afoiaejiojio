//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct account {
    char name[50];
    int account_number;
    double balance;
};

struct bank {
    char name[50];
    struct account accounts[100];
    int num_accounts;
};

void create_account(struct bank *bank, char *name, int account_number, double balance) {
    strcpy(bank->accounts[bank->num_accounts].name, name);
    bank->accounts[bank->num_accounts].account_number = account_number;
    bank->accounts[bank->num_accounts].balance = balance;
    bank->num_accounts++;
}

void deposit(struct bank *bank, int account_number, double amount) {
    for (int i = 0; i < bank->num_accounts; i++) {
        if (bank->accounts[i].account_number == account_number) {
            bank->accounts[i].balance += amount;
            break;
        }
    }
}

void withdraw(struct bank *bank, int account_number, double amount) {
    for (int i = 0; i < bank->num_accounts; i++) {
        if (bank->accounts[i].account_number == account_number) {
            if (bank->accounts[i].balance >= amount) {
                bank->accounts[i].balance -= amount;
            } else {
                printf("Insufficient funds\n");
            }
            break;
        }
    }
}

void print_account(struct bank *bank, int account_number) {
    for (int i = 0; i < bank->num_accounts; i++) {
        if (bank->accounts[i].account_number == account_number) {
            printf("Name: %s\n", bank->accounts[i].name);
            printf("Account Number: %d\n", bank->accounts[i].account_number);
            printf("Balance: %.2f\n", bank->accounts[i].balance);
            break;
        }
    }
}

void print_all_accounts(struct bank *bank) {
    for (int i = 0; i < bank->num_accounts; i++) {
        printf("Name: %s\n", bank->accounts[i].name);
        printf("Account Number: %d\n", bank->accounts[i].account_number);
        printf("Balance: %.2f\n", bank->accounts[i].balance);
        printf("\n");
    }
}

int main() {
    struct bank bank;
    strcpy(bank.name, "First National Bank");
    bank.num_accounts = 0;

    create_account(&bank, "John Doe", 123456789, 1000.00);
    create_account(&bank, "Jane Doe", 987654321, 2000.00);

    deposit(&bank, 123456789, 500.00);
    withdraw(&bank, 987654321, 1000.00);

    print_account(&bank, 123456789);
    print_all_accounts(&bank);

    return 0;
}