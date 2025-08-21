//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 5
#define INITIAL_BALANCE 1000

pthread_mutex_t balance_mutex;
pthread_cond_t condition;

int bank_balance = INITIAL_BALANCE;

void* deposit(void* arg) {
    int deposit_amount = rand() % 100 + 1; // Random deposit amount between 1 and 100
    pthread_mutex_lock(&balance_mutex); // Locking the balance while we modify it
    printf("Thread %ld: Depositing $%d...\n", (long)arg, deposit_amount);
    bank_balance += deposit_amount;
    printf("Thread %ld: New balance after deposit: $%d\n", (long)arg, bank_balance);
    pthread_mutex_unlock(&balance_mutex); // Unlocking the balance 
    pthread_cond_broadcast(&condition); // Notifying any waiting threads
    return NULL;
}

void* withdraw(void* arg) {
    int withdraw_amount = rand() % 100 + 1; // Random withdraw amount between 1 and 100
    pthread_mutex_lock(&balance_mutex); // Locking the balance 
    while (bank_balance < withdraw_amount) {
        printf("Thread %ld: Insufficient funds for a withdrawal of $%d. Current balance: $%d. Waiting...\n", (long)arg, withdraw_amount, bank_balance);
        pthread_cond_wait(&condition, &balance_mutex); // Waiting for a signal that funds are available
    }
    printf("Thread %ld: Withdrawing $%d...\n", (long)arg, withdraw_amount);
    bank_balance -= withdraw_amount;
    printf("Thread %ld: New balance after withdrawal: $%d\n", (long)arg, bank_balance);
    pthread_mutex_unlock(&balance_mutex); // Unlocking the balance 
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    pthread_mutex_init(&balance_mutex, NULL); // Initializing the mutex
    pthread_cond_init(&condition, NULL); // Initializing the condition variable

    // Creating threads for deposits and withdrawals
    for (long i = 0; i < NUM_THREADS; i++) {
        if (i % 2 == 0) {
            pthread_create(&threads[i], NULL, deposit, (void*)i); // Even threads will deposit
        } else {
            pthread_create(&threads[i], NULL, withdraw, (void*)i); // Odd threads will withdraw
        }
    }

    // Joining threads 
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Final bank balance: $%d\n", bank_balance);

    // Cleaning up
    pthread_mutex_destroy(&balance_mutex);
    pthread_cond_destroy(&condition);

    return 0;
}