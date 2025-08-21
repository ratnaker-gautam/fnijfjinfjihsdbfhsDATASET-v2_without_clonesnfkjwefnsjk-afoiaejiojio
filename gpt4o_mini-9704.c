//GPT-4o-mini DATASET v1.0 Category: Banking Record System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define MAX_ACCOUNTS 100

typedef struct {
    int accountNumber;
    char name[30];
    double balance;
    pthread_mutex_t lock;
} Account;

Account accounts[MAX_ACCOUNTS];
int accountCount = 0;

void* createAccount(void* arg) {
    Account* newAccount = (Account*)arg;
    
    pthread_mutex_lock(&newAccount->lock);
    accounts[accountCount] = *newAccount;
    accountCount++;
    pthread_mutex_unlock(&newAccount->lock);

    printf("Account created: %s (Account Number: %d) with initial balance: $%.2f\n",
           newAccount->name, newAccount->accountNumber, newAccount->balance);
    return NULL;
}

void* deposit(void* arg) {
    int accountNumber = *((int*)arg);
    double amount;
    
    printf("Enter deposit amount for account %d: ", accountNumber);
    scanf("%lf", &amount);
    
    if (amount <= 0) {
        printf("Invalid deposit amount. Please try again.\n");
        return NULL;
    }

    for (int i = 0; i < accountCount; i++) {
        if (accounts[i].accountNumber == accountNumber) {
            pthread_mutex_lock(&accounts[i].lock);
            accounts[i].balance += amount;
            pthread_mutex_unlock(&accounts[i].lock);
            printf("Deposited $%.2f to account %d. New balance: $%.2f\n", amount, accountNumber, accounts[i].balance);
            return NULL;
        }
    }
    printf("Account not found: %d\n", accountNumber);
    return NULL;
}

void* withdraw(void* arg) {
    int accountNumber = *((int*)arg);
    double amount;

    printf("Enter withdraw amount for account %d: ", accountNumber);
    scanf("%lf", &amount);

    if (amount <= 0) {
        printf("Invalid withdraw amount. Please try again.\n");
        return NULL;
    }

    for (int i = 0; i < accountCount; i++) {
        if (accounts[i].accountNumber == accountNumber) {
            pthread_mutex_lock(&accounts[i].lock);
            if (accounts[i].balance >= amount) {
                accounts[i].balance -= amount;
                printf("Withdrew $%.2f from account %d. New balance: $%.2f\n", amount, accountNumber, accounts[i].balance);
            } else {
                printf("Insufficient funds in account %d.\n", accountNumber);
            }
            pthread_mutex_unlock(&accounts[i].lock);
            return NULL;
        }
    }
    printf("Account not found: %d\n", accountNumber);
    return NULL;
}

void* displayAccount(void* arg) {
    int accountNumber = *((int*)arg);

    for (int i = 0; i < accountCount; i++) {
        if (accounts[i].accountNumber == accountNumber) {
            printf("Account Number: %d\nName: %s\nBalance: $%.2f\n",
                   accounts[i].accountNumber, accounts[i].name, accounts[i].balance);
            return NULL;
        }
    }
    printf("Account not found: %d\n", accountNumber);
    return NULL;
}

int main() {
    pthread_t thread[100];
    char command[30];
    
    // Initializing account mutexes
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        pthread_mutex_init(&accounts[i].lock, NULL);
    }

    while (1) {
        printf("Enter command (create, deposit, withdraw, display, exit): ");
        scanf("%s", command);

        if (strcmp(command, "create") == 0) {
            Account newAccount;
            printf("Enter Account Number: ");
            scanf("%d", &newAccount.accountNumber);
            printf("Enter Name: ");
            scanf("%s", newAccount.name);
            printf("Enter Initial Balance: ");
            scanf("%lf", &newAccount.balance);
            pthread_create(&thread[accountCount], NULL, createAccount, (void*)&newAccount);
        } else if (strcmp(command, "deposit") == 0) {
            int accountNumber;
            printf("Enter Account Number to Deposit to: ");
            scanf("%d", &accountNumber);
            pthread_create(&thread[accountCount], NULL, deposit, (void*)&accountNumber);
        } else if (strcmp(command, "withdraw") == 0) {
            int accountNumber;
            printf("Enter Account Number to Withdraw from: ");
            scanf("%d", &accountNumber);
            pthread_create(&thread[accountCount], NULL, withdraw, (void*)&accountNumber);
        } else if (strcmp(command, "display") == 0) {
            int accountNumber;
            printf("Enter Account Number to Display: ");
            scanf("%d", &accountNumber);
            pthread_create(&thread[accountCount], NULL, displayAccount, (void*)&accountNumber);
        } else if (strcmp(command, "exit") == 0) {
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }

        // Wait for the last thread to finish before proceeding
        if (accountCount > 0) {
            pthread_join(thread[accountCount - 1], NULL);
        }
    }

    // Cleanup
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        pthread_mutex_destroy(&accounts[i].lock);
    }
    
    return 0;
}