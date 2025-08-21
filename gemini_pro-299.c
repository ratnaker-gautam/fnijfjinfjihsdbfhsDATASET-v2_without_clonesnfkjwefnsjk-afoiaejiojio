//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the account struct
typedef struct account {
    char *name;
    int account_number;
    double balance;
} account;

// Define the bank struct
typedef struct bank {
    char *name;
    int num_accounts;
    account *accounts;
} bank;

// Create a new bank
bank *create_bank(char *name) {
    bank *new_bank = malloc(sizeof(bank));
    new_bank->name = malloc(strlen(name) + 1);
    strcpy(new_bank->name, name);
    new_bank->num_accounts = 0;
    new_bank->accounts = NULL;
    return new_bank;
}

// Add an account to a bank
void add_account(bank *bank, char *name, int account_number, double balance) {
    bank->num_accounts++;
    bank->accounts = realloc(bank->accounts, bank->num_accounts * sizeof(account));
    account *new_account = &bank->accounts[bank->num_accounts - 1];
    new_account->name = malloc(strlen(name) + 1);
    strcpy(new_account->name, name);
    new_account->account_number = account_number;
    new_account->balance = balance;
}

// Get the balance of an account
double get_balance(bank *bank, int account_number) {
    for (int i = 0; i < bank->num_accounts; i++) {
        if (bank->accounts[i].account_number == account_number) {
            return bank->accounts[i].balance;
        }
    }
    return -1; // Account not found
}

// Withdraw money from an account
void withdraw_money(bank *bank, int account_number, double amount) {
    for (int i = 0; i < bank->num_accounts; i++) {
        if (bank->accounts[i].account_number == account_number) {
            if (bank->accounts[i].balance >= amount) {
                bank->accounts[i].balance -= amount;
                printf("Withdrawal successful. New balance: %f\n", bank->accounts[i].balance);
            } else {
                printf("Insufficient funds. Withdrawal failed.\n");
            }
            return;
        }
    }
    printf("Account not found. Withdrawal failed.\n");
}

// Deposit money into an account
void deposit_money(bank *bank, int account_number, double amount) {
    for (int i = 0; i < bank->num_accounts; i++) {
        if (bank->accounts[i].account_number == account_number) {
            bank->accounts[i].balance += amount;
            printf("Deposit successful. New balance: %f\n", bank->accounts[i].balance);
            return;
        }
    }
    printf("Account not found. Deposit failed.\n");
}

// Close an account
void close_account(bank *bank, int account_number) {
    for (int i = 0; i < bank->num_accounts; i++) {
        if (bank->accounts[i].account_number == account_number) {
            free(bank->accounts[i].name);
            for (int j = i + 1; j < bank->num_accounts; j++) {
                bank->accounts[j - 1] = bank->accounts[j];
            }
            bank->num_accounts--;
            bank->accounts = realloc(bank->accounts, bank->num_accounts * sizeof(account));
            printf("Account closed successfully.\n");
            return;
        }
    }
    printf("Account not found. Close failed.\n");
}

// Print the details of an account
void print_account(bank *bank, int account_number) {
    for (int i = 0; i < bank->num_accounts; i++) {
        if (bank->accounts[i].account_number == account_number) {
            printf("Account holder: %s\n", bank->accounts[i].name);
            printf("Account number: %d\n", bank->accounts[i].account_number);
            printf("Balance: %f\n", bank->accounts[i].balance);
            return;
        }
    }
    printf("Account not found.\n");
}

// Print the details of all accounts in a bank
void print_all_accounts(bank *bank) {
    for (int i = 0; i < bank->num_accounts; i++) {
        printf("Account holder: %s\n", bank->accounts[i].name);
        printf("Account number: %d\n", bank->accounts[i].account_number);
        printf("Balance: %f\n", bank->accounts[i].balance);
        printf("\n");
    }
}

// Free the memory allocated to a bank
void free_bank(bank *bank) {
    for (int i = 0; i < bank->num_accounts; i++) {
        free(bank->accounts[i].name);
    }
    free(bank->accounts);
    free(bank->name);
    free(bank);
}

// Main function
int main() {
    // Create a new bank
    bank *bank = create_bank("First National Bank");

    // Add some accounts to the bank
    add_account(bank, "John Doe", 12345, 1000.00);
    add_account(bank, "Jane Doe", 23456, 2000.00);
    add_account(bank, "Bill Smith", 34567, 3000.00);

    // Get the balance of an account
    double balance = get_balance(bank, 12345);
    printf("Balance of account 12345: %f\n", balance);

    // Withdraw money from an account
    withdraw_money(bank, 12345, 500.00);

    // Deposit money into an account
    deposit_money(bank, 23456, 1000.00);

    // Close an account
    close_account(bank, 34567);

    // Print the details of an account
    print_account(bank, 12345);

    // Print the details of all accounts in the bank
    print_all_accounts(bank);

    // Free the memory allocated to the bank
    free_bank(bank);

    return 0;
}