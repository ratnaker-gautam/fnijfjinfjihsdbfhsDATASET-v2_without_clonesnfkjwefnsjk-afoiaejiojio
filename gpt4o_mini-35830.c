//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 5
#define NUM_OPERATIONS 10
#define INITIAL_BALANCE 1000

typedef struct {
    int id;
    char operation; // 'd' for deposit, 'w' for withdrawal
    int amount;
} Transaction;

typedef struct {
    int balance;
    pthread_mutex_t mutex;
} BankAccount;

BankAccount account;

void* perform_transaction(void* arg) {
    Transaction* transaction = (Transaction*)arg;

    for (int i = 0; i < NUM_OPERATIONS; i++) {
        sleep(1); // simulate some delay

        if (transaction->operation == 'd') {
            pthread_mutex_lock(&account.mutex);
            account.balance += transaction->amount;
            printf("Thread %d deposited %d. New balance: %d\n", 
                    transaction->id, transaction->amount, account.balance);
            pthread_mutex_unlock(&account.mutex);
        } else if (transaction->operation == 'w') {
            pthread_mutex_lock(&account.mutex);
            if (account.balance >= transaction->amount) {
                account.balance -= transaction->amount;
                printf("Thread %d withdrew %d. New balance: %d\n", 
                        transaction->id, transaction->amount, account.balance);
            } else {
                printf("Thread %d attempted to withdraw %d, but insufficient funds. Current balance: %d\n", 
                        transaction->id, transaction->amount, account.balance);
            }
            pthread_mutex_unlock(&account.mutex);
        }
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    Transaction transactions[NUM_THREADS];
    
    // Initialize the bank account
    account.balance = INITIAL_BALANCE;
    pthread_mutex_init(&account.mutex, NULL);

    // Create threads for deposits
    for (int i = 0; i < NUM_THREADS / 2; i++) {
        transactions[i].id = i;
        transactions[i].operation = 'd'; // deposit
        transactions[i].amount = rand() % 100 + 1; // random deposit amount between 1 and 100
        pthread_create(&threads[i], NULL, perform_transaction, (void*)&transactions[i]);
    }

    // Create threads for withdrawals
    for (int i = NUM_THREADS / 2; i < NUM_THREADS; i++) {
        transactions[i].id = i;
        transactions[i].operation = 'w'; // withdrawal
        transactions[i].amount = rand() % 150 + 1; // random withdrawal amount between 1 and 150
        pthread_create(&threads[i], NULL, perform_transaction, (void*)&transactions[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Clean up
    pthread_mutex_destroy(&account.mutex);
    
    printf("Final account balance: %d\n", account.balance);
    return 0;
}