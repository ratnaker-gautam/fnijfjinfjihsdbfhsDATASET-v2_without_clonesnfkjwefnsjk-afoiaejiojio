//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct account {
    char name[50];
    char account_number[20];
    float balance;
};

struct bank {
    char bank_name[50];
    char bank_code[20];
    struct account accounts[100];
};

void create_account(struct bank *bank, char *name, char *account_number, float balance) {
    int i;
    for (i = 0; i < 100; i++) {
        if (strcmp(bank->accounts[i].name, "") == 0) {
            strcpy(bank->accounts[i].name, name);
            strcpy(bank->accounts[i].account_number, account_number);
            bank->accounts[i].balance = balance;
            break;
        }
    }
}

void deposit(struct bank *bank, char *account_number, float amount) {
    int i;
    for (i = 0; i < 100; i++) {
        if (strcmp(bank->accounts[i].account_number, account_number) == 0) {
            bank->accounts[i].balance += amount;
            break;
        }
    }
}

void withdraw(struct bank *bank, char *account_number, float amount) {
    int i;
    for (i = 0; i < 100; i++) {
        if (strcmp(bank->accounts[i].account_number, account_number) == 0) {
            if (bank->accounts[i].balance >= amount) {
                bank->accounts[i].balance -= amount;
            } else {
                printf("Insufficient balance\n");
            }
            break;
        }
    }
}

void print_account(struct bank *bank, char *account_number) {
    int i;
    for (i = 0; i < 100; i++) {
        if (strcmp(bank->accounts[i].account_number, account_number) == 0) {
            printf("Name: %s\n", bank->accounts[i].name);
            printf("Account Number: %s\n", bank->accounts[i].account_number);
            printf("Balance: %.2f\n", bank->accounts[i].balance);
            break;
        }
    }
}

int main() {
    struct bank bank;
    strcpy(bank.bank_name, "My Bank");
    strcpy(bank.bank_code, "MYBK");
    create_account(&bank, "John Doe", "1234567890", 1000.00);
    create_account(&bank, "Jane Doe", "0987654321", 2000.00);
    deposit(&bank, "1234567890", 500.00);
    withdraw(&bank, "0987654321", 300.00);
    print_account(&bank, "1234567890");
    print_account(&bank, "0987654321");
    return 0;
}