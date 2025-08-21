//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define THREAD_COUNT 5
#define TRANSFER_AMOUNT 100
#define INITIAL_BALANCE 1000

typedef struct {
    int balance;
    pthread_mutex_t lock;
} BankAccount;

void initialize_account(BankAccount *account) {
    account->balance = INITIAL_BALANCE;
    pthread_mutex_init(&account->lock, NULL);
}

void deposit(BankAccount *account, int amount) {
    pthread_mutex_lock(&account->lock);
    account->balance += amount;
    printf("Deposited: $%d | New Balance: $%d\n", amount, account->balance);
    pthread_mutex_unlock(&account->lock);
}

void withdraw(BankAccount *account, int amount) {
    pthread_mutex_lock(&account->lock);
    if (account->balance >= amount) {
        account->balance -= amount;
        printf("Withdrew: $%d | New Balance: $%d\n", amount, account->balance);
    } else {
        printf("Failed to Withdraw: $%d | Insufficient funds. Current Balance: $%d\n", amount, account->balance);
    }
    pthread_mutex_unlock(&account->lock);
}

void *bank_operations(void *arg) {
    BankAccount *account = (BankAccount *)arg;
    for (int i = 0; i < THREAD_COUNT; i++) {
        deposit(account, TRANSFER_AMOUNT);
        sleep(1);
        withdraw(account, TRANSFER_AMOUNT / 2);
        sleep(1);
    }
    return NULL;
}

int main() {
    printf("Welcome to the grateful bank account simulation!\n");
    
    BankAccount account;
    initialize_account(&account);

    pthread_t threads[THREAD_COUNT];

    // Create threads for bank operations
    for (int i = 0; i < THREAD_COUNT; i++) {
        if (pthread_create(&threads[i], NULL, bank_operations, (void *)&account) != 0) {
            fprintf(stderr, "Error creating thread %d\n", i);
            return EXIT_FAILURE;
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Final Balance: $%d\n", account.balance);
    printf("Thank you for using our bank account simulation! Your funds are safe and sound!\n");

    // Clean up
    pthread_mutex_destroy(&account.lock);

    return EXIT_SUCCESS;
}