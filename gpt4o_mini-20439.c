//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_CUSTOMERS 5
#define NUM_TRANSACTIONS 10
#define INITIAL_BALANCE 1000

// Structure to hold bank account information
typedef struct {
    int balance;
    pthread_mutex_t mutex; // Mutex for thread-safe access to balance
} BankAccount;

// Function for a customer to perform transactions
void* customer_transaction(void* arg) {
    BankAccount* account = (BankAccount*)arg;
    int total_deposits = 0;
    int total_withdrawals = 0;

    for (int i = 0; i < NUM_TRANSACTIONS; i++) {
        int transaction_type = rand() % 2; // Randomly choose deposit (0) or withdrawal (1)
        int amount = (rand() % 100) + 1; // Random amount between 1 and 100

        if (transaction_type == 0) { // Deposit
            pthread_mutex_lock(&account->mutex);
            account->balance += amount;
            total_deposits += amount;
            printf("Customer %lu deposited %d. New balance: %d\n", pthread_self(), amount, account->balance);
            pthread_mutex_unlock(&account->mutex);
        } else { // Withdrawal
            pthread_mutex_lock(&account->mutex);
            if (account->balance >= amount) {
                account->balance -= amount;
                total_withdrawals += amount;
                printf("Customer %lu withdrew %d. New balance: %d\n", pthread_self(), amount, account->balance);
            } else {
                printf("Customer %lu attempted to withdraw %d but only %d is available.\n", pthread_self(), amount, account->balance);
            }
            pthread_mutex_unlock(&account->mutex);
        }

        usleep(rand() % 500000); // Sleep for a random time to simulate real-life delay
    }

    printf("Customer %lu completed: Total Deposits: %d, Total Withdrawals: %d\n", pthread_self(), total_deposits, total_withdrawals);
    return NULL;
}

int main() {
    pthread_t customers[NUM_CUSTOMERS];
    BankAccount account;
    account.balance = INITIAL_BALANCE;
    pthread_mutex_init(&account.mutex, NULL);

    // Create customer threads
    for (int i = 0; i < NUM_CUSTOMERS; i++) {
        if (pthread_create(&customers[i], NULL, customer_transaction, (void*)&account) != 0) {
            perror("Failed to create thread");
            return EXIT_FAILURE;
        }
    }

    // Wait for all customer threads to finish
    for (int i = 0; i < NUM_CUSTOMERS; i++) {
        pthread_join(customers[i], NULL);
    }

    printf("Final account balance: %d\n", account.balance);
    pthread_mutex_destroy(&account.mutex); // Cleanup
    return EXIT_SUCCESS;
}