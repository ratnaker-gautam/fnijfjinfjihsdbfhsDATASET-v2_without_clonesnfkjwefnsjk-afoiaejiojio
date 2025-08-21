//GPT-4o-mini DATASET v1.0 Category: Banking Record System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_USERS 5

typedef struct {
    int account_number;
    double balance;
    pthread_mutex_t lock;
} BankAccount;

void* check_balance(void* arg) {
    BankAccount* account = (BankAccount*)arg;
    pthread_mutex_lock(&account->lock);
    printf("User accessing account %d, Balance: $%.2f\n", account->account_number, account->balance);
    pthread_mutex_unlock(&account->lock);
    return NULL;
}

void* deposit(void* arg) {
    BankAccount* account = (BankAccount*)arg;
    double amount = (rand() % 100) + 1;  // deposit an amount between $1 and $100
    pthread_mutex_lock(&account->lock);
    account->balance += amount;
    printf("User depositing $%.2f to account %d. New Balance: $%.2f\n", amount, account->account_number, account->balance);
    pthread_mutex_unlock(&account->lock);
    return NULL;
}

void* withdraw(void* arg) {
    BankAccount* account = (BankAccount*)arg;
    double amount = (rand() % 100) + 1;  // withdraw an amount between $1 and $100
    pthread_mutex_lock(&account->lock);
    
    if (account->balance >= amount) {
        account->balance -= amount;
        printf("User withdrawing $%.2f from account %d. New Balance: $%.2f\n", amount, account->account_number, account->balance);
    } else {
        printf("User attempted to withdraw $%.2f from account %d, but insufficient funds. Balance: $%.2f\n", amount, account->account_number, account->balance);
    }

    pthread_mutex_unlock(&account->lock);
    return NULL;
}

int main() {
    srand(time(NULL));  // Seed random number generator

    BankAccount account;
    account.account_number = 123456;
    account.balance = 500.00;  // Initial balance
    pthread_mutex_init(&account.lock, NULL);

    pthread_t users[NUM_USERS];

    // Create threads for users performing operations
    for (int i = 0; i < NUM_USERS; ++i) {
        pthread_create(&users[i], NULL, check_balance, (void*)&account);
        pthread_create(&users[i], NULL, deposit, (void*)&account);
        pthread_create(&users[i], NULL, withdraw, (void*)&account);
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_USERS; ++i) {
        pthread_join(users[i], NULL);
    }

    pthread_mutex_destroy(&account.lock);
    printf("Final Balance of Account %d: $%.2f\n", account.account_number, account.balance);
    return 0;
}