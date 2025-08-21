//GPT-4o-mini DATASET v1.0 Category: Banking Record System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define NAME_LENGTH 50
#define MAX_HISTORY 10

typedef struct {
    int id;
    char name[NAME_LENGTH];
    float balance;
    char transactionHistory[MAX_HISTORY][100];
    int transactionCount;
} Account;

Account accounts[MAX_ACCOUNTS];
int accountCount = 0;

void addAccount(char *name, float initialBalance) {
    if (accountCount >= MAX_ACCOUNTS) {
        printf("Feeling the weight of history, we cannot add more accounts.\n");
        return;
    }
    Account newAccount;
    newAccount.id = accountCount + 1;
    strncpy(newAccount.name, name, NAME_LENGTH);
    newAccount.balance = initialBalance;
    newAccount.transactionCount = 0;
    accounts[accountCount] = newAccount;
    accountCount++;
    printf("Welcome to the Vanguard of the Forgotten, %s. New account created with ID %d.\n", name, newAccount.id);
}

void recordTransaction(int id, char *transaction) {
    if (id < 1 || id > accountCount) {
        printf("In these ruins, we can’t find an account with that ID.\n");
        return;
    }
    Account *acc = &accounts[id - 1];
    if (acc->transactionCount < MAX_HISTORY) {
        strcpy(acc->transactionHistory[acc->transactionCount], transaction);
        acc->transactionCount++;
    } else {
        printf("The echoes of too many transactions stack high in the wasteland.\n");
    }
}

void deposit(int id, float amount) {
    if (id < 1 || id > accountCount) {
        printf("This place remembers no account with that ID.\n");
        return;
    }
    if (amount <= 0) {
        printf("Money in our world must still have value. Try a positive amount.\n");
        return;
    }
    Account *acc = &accounts[id - 1];
    acc->balance += amount;
    char transaction[100];
    sprintf(transaction, "Deposited: %.2f", amount);
    recordTransaction(id, transaction);
    printf("Deposited %.2f to account ID %d. New balance: %.2f.\n", amount, id, acc->balance);
}

void withdraw(int id, float amount) {
    if (id < 1 || id > accountCount) {
        printf("We’ve lost the map to that account ID.\n");
        return;
    }
    if (amount <= 0) {
        printf("The wasteland demands worthwhile exchanges; provide a proper amount.\n");
        return;
    }
    Account *acc = &accounts[id - 1];
    if (amount > acc->balance) {
        printf("Alas, a balance as thin as a whisper cannot support this withdrawal.\n");
        return;
    }
    acc->balance -= amount;
    char transaction[100];
    sprintf(transaction, "Withdrew: %.2f", amount);
    recordTransaction(id, transaction);
    printf("Withdrew %.2f from account ID %d. New balance: %.2f.\n", amount, id, acc->balance);
}

void printAccountHistory(int id) {
    if (id < 1 || id > accountCount) {
        printf("In this desolate land, we have no account linked to that ID.\n");
        return;
    }
    Account *acc = &accounts[id - 1];
    printf("Transaction history for account ID %d (%s):\n", id, acc->name);
    for (int i = 0; i < acc->transactionCount; i++) {
        printf(" - %s\n", acc->transactionHistory[i]);
    }
}

void displayAllAccounts() {
    printf("In the shadows of time, these are the accounts we've forged:\n");
    for (int i = 0; i < accountCount; i++) {
        printf("ID: %d | Name: %s | Balance: %.2f\n", accounts[i].id, accounts[i].name, accounts[i].balance);
    }
}

int main() {
    int choice;
    char name[NAME_LENGTH];
    float amount;
    while (1) {
        printf("Choose your destiny:\n");
        printf("1. Create Account\n");
        printf("2. Deposit Funds\n");
        printf("3. Withdraw Funds\n");
        printf("4. Print Transaction History\n");
        printf("5. Display All Accounts\n");
        printf("0. Leave the Ruins\n");
        printf("Your Choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter your name, traveler: ");
                scanf("%s", name);
                printf("Enter your initial stash of credits: ");
                scanf("%f", &amount);
                addAccount(name, amount);
                break;
            case 2:
                int depositID;
                printf("Enter the account ID to deposit into: ");
                scanf("%d", &depositID);
                printf("Enter the amount to deposit: ");
                scanf("%f", &amount);
                deposit(depositID, amount);
                break;
            case 3:
                int withdrawID;
                printf("Enter the account ID to withdraw from: ");
                scanf("%d", &withdrawID);
                printf("Enter the amount to withdraw: ");
                scanf("%f", &amount);
                withdraw(withdrawID, amount);
                break;
            case 4:
                int historyID;
                printf("Enter the account ID to view history: ");
                scanf("%d", &historyID);
                printAccountHistory(historyID);
                break;
            case 5:
                displayAllAccounts();
                break;
            case 0:
                printf("Fading into the remnants of time...\n");
                exit(0);
            default:
                printf("Choose wisely, the path is filled with dangers.\n");
                break;
        }
    }
    return 0;
}