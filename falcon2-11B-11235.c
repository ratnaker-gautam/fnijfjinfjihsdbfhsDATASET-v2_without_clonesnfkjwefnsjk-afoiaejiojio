//Falcon2-11B DATASET v1.0 Category: Banking Record System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Struct to represent a bank account
struct account {
    char name[50];
    int balance;
    char account_type[20];
    char branch[20];
};

// Function to add a new account
int addAccount(struct account* accounts, int num_accounts, char* name, int balance, char* account_type, char* branch) {
    struct account newAccount;
    strcpy(newAccount.name, name);
    newAccount.balance = balance;
    strcpy(newAccount.account_type, account_type);
    strcpy(newAccount.branch, branch);
    accounts[num_accounts] = newAccount;
    return num_accounts + 1;
}

// Function to search for an account
int searchAccount(struct account* accounts, int num_accounts, char* name) {
    int i;
    for (i = 0; i < num_accounts; i++) {
        if (strcmp(accounts[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to update an account
int updateAccount(struct account* accounts, int num_accounts, char* name, int balance, char* account_type, char* branch) {
    int index = searchAccount(accounts, num_accounts, name);
    if (index!= -1) {
        strcpy(accounts[index].name, name);
        accounts[index].balance = balance;
        strcpy(accounts[index].account_type, account_type);
        strcpy(accounts[index].branch, branch);
    }
    return index;
}

// Function to delete an account
int deleteAccount(struct account* accounts, int num_accounts, char* name) {
    int i;
    for (i = 0; i < num_accounts; i++) {
        if (strcmp(accounts[i].name, name) == 0) {
            memmove(&accounts[i], &accounts[i + 1], (num_accounts - i) * sizeof(struct account));
            num_accounts--;
            return i;
        }
    }
    return -1;
}

// Function to display all accounts
void displayAccounts(struct account* accounts, int num_accounts) {
    int i;
    for (i = 0; i < num_accounts; i++) {
        printf("Account Name: %s\n", accounts[i].name);
        printf("Account Type: %s\n", accounts[i].account_type);
        printf("Balance: %d\n", accounts[i].balance);
        printf("Branch: %s\n", accounts[i].branch);
        printf("\n");
    }
}

int main() {
    struct account accounts[10];
    int num_accounts = 0;

    // Add new accounts
    addAccount(&accounts[num_accounts], num_accounts, "John Doe", 1000, "Savings", "ABC Branch");
    addAccount(&accounts[num_accounts], num_accounts, "Jane Smith", 2000, "Current", "XYZ Branch");
    addAccount(&accounts[num_accounts], num_accounts, "Bob Johnson", 500, "Savings", "XYZ Branch");

    // Search for an account
    int index = searchAccount(&accounts[num_accounts], num_accounts, "Bob Johnson");
    if (index!= -1) {
        printf("Account found at index %d\n", index);
    } else {
        printf("Account not found\n");
    }

    // Update an account
    updateAccount(&accounts[num_accounts], num_accounts, "Bob Johnson", 1000, "Savings", "ABC Branch");

    // Delete an account
    int deleteIndex = deleteAccount(&accounts[num_accounts], num_accounts, "Jane Smith");
    if (deleteIndex!= -1) {
        printf("Account deleted at index %d\n", deleteIndex);
    } else {
        printf("Account not found\n");
    }

    // Display all accounts
    displayAccounts(&accounts[num_accounts], num_accounts);

    return 0;
}