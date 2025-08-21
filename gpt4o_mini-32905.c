//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_ACCOUNTS 5
#define NUM_OPERATIONS 10

typedef struct {
    int account_number;
    double balance;
    pthread_mutex_t lock;
} BankAccount;

BankAccount accounts[NUM_ACCOUNTS];

void* deposit(void* arg) {
    BankAccount* account = (BankAccount*)arg;
    for (int i = 0; i < NUM_OPERATIONS; ++i) {
        double amount = (rand() % 100) + 1; // Amount between 1 to 100
        pthread_mutex_lock(&account->lock);
        account->balance += amount;
        printf("Deposited $%.2f to account %d. New balance: $%.2f\n", amount, account->account_number, account->balance);
        pthread_mutex_unlock(&account->lock);
        usleep(100000); // Sleep for 100ms
    }
    return NULL;
}

void* withdraw(void* arg) {
    BankAccount* account = (BankAccount*)arg;
    for (int i = 0; i < NUM_OPERATIONS; ++i) {
        double amount = (rand() % 50) + 1; // Amount between 1 to 50
        pthread_mutex_lock(&account->lock);
        if (account->balance >= amount) {
            account->balance -= amount;
            printf("Withdrew $%.2f from account %d. New balance: $%.2f\n", amount, account->account_number, account->balance);
        } else {
            printf("Failed to withdraw $%.2f from account %d. Insufficient funds (balance: $%.2f)\n", amount, account->account_number, account->balance);
        }
        pthread_mutex_unlock(&account->lock);
        usleep(100000); // Sleep for 100ms
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Initialize bank accounts
    for (int i = 0; i < NUM_ACCOUNTS; ++i) {
        accounts[i].account_number = i + 1;
        accounts[i].balance = 1000.0; // Starting balance $1000
        pthread_mutex_init(&accounts[i].lock, NULL);
    }

    pthread_t deposit_threads[NUM_ACCOUNTS];
    pthread_t withdraw_threads[NUM_ACCOUNTS];

    // Create deposit and withdraw threads for each account
    for (int i = 0; i < NUM_ACCOUNTS; ++i) {
        pthread_create(&deposit_threads[i], NULL, deposit, (void*)&accounts[i]);
        pthread_create(&withdraw_threads[i], NULL, withdraw, (void*)&accounts[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_ACCOUNTS; ++i) {
        pthread_join(deposit_threads[i], NULL);
        pthread_join(withdraw_threads[i], NULL);
    }

    // Clean up
    for (int i = 0; i < NUM_ACCOUNTS; ++i) {
        pthread_mutex_destroy(&accounts[i].lock);
    }

    // Print final balances
    for (int i = 0; i < NUM_ACCOUNTS; ++i) {
        printf("Final balance of account %d: $%.2f\n", accounts[i].account_number, accounts[i].balance);
    }

    return 0;
}