//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: optimized
#include <stdio.h>
#define MAX_SIZE 100

struct account {
    int account_number;
    char name[50];
    double balance;
};

struct bank {
    int num_accounts;
    struct account accounts[MAX_SIZE];
};

void create_account(struct bank *bank, int account_number, char *name, double balance) {
    if (bank->num_accounts >= MAX_SIZE) {
        printf("Cannot create more accounts.\n");
        return;
    }

    bank->accounts[bank->num_accounts].account_number = account_number;
    strcpy(bank->accounts[bank->num_accounts].name, name);
    bank->accounts[bank->num_accounts].balance = balance;

    bank->num_accounts++;
}

void deposit(struct bank *bank, int account_number, double amount) {
    for (int i = 0; i < bank->num_accounts; i++) {
        if (bank->accounts[i].account_number == account_number) {
            bank->accounts[i].balance += amount;
            printf("Deposited %.2f into account %d.\n", amount, account_number);
            return;
        }
    }

    printf("Account number %d not found.\n", account_number);
}

void withdraw(struct bank *bank, int account_number, double amount) {
    for (int i = 0; i < bank->num_accounts; i++) {
        if (bank->accounts[i].account_number == account_number) {
            if (bank->accounts[i].balance >= amount) {
                bank->accounts[i].balance -= amount;
                printf("Withdrew %.2f from account %d.\n", amount, account_number);
            } else {
                printf("Insufficient funds in account %d.\n", account_number);
            }
            return;
        }
    }

    printf("Account number %d not found.\n", account_number);
}

void transfer(struct bank *bank, int from_account_number, int to_account_number, double amount) {
    for (int i = 0; i < bank->num_accounts; i++) {
        if (bank->accounts[i].account_number == from_account_number) {
            if (bank->accounts[i].balance >= amount) {
                bank->accounts[i].balance -= amount;
                for (int j = 0; j < bank->num_accounts; j++) {
                    if (bank->accounts[j].account_number == to_account_number) {
                        bank->accounts[j].balance += amount;
                        printf("Transferred %.2f from account %d to account %d.\n", amount, from_account_number, to_account_number);
                        return;
                    }
                }
                printf("Account number %d not found.\n", to_account_number);
                bank->accounts[i].balance += amount;
                return;
            } else {
                printf("Insufficient funds in account %d.\n", from_account_number);
                return;
            }
        }
    }

    printf("Account number %d not found.\n", from_account_number);
}

void print_accounts(struct bank *bank) {
    printf("\nAccounts:\n");
    for (int i = 0; i < bank->num_accounts; i++) {
        printf("Account number: %d\n", bank->accounts[i].account_number);
        printf("Name: %s\n", bank->accounts[i].name);
        printf("Balance: %.2f\n\n", bank->accounts[i].balance);
    }
}

int main() {
    struct bank bank;
    bank.num_accounts = 0;

    create_account(&bank, 12345, "John Doe", 1000.00);
    create_account(&bank, 23456, "Jane Smith", 2000.00);
    create_account(&bank, 34567, "Bob Jones", 3000.00);

    deposit(&bank, 12345, 500.00);
    withdraw(&bank, 23456, 1000.00);
    transfer(&bank, 34567, 12345, 200.00);

    print_accounts(&bank);

    return 0;
}