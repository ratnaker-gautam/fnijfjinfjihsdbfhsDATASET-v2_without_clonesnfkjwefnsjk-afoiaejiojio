//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define INITIAL_BALANCE 1000
#define NUM_THREADS 10
#define NUM_TRANSACTIONS 5

pthread_mutex_t mutex;
int bank_balance = INITIAL_BALANCE;

void* deposit(void* arg) {
    int transaction_amount = rand() % 100 + 1; // Deposit between $1 and $100
    pthread_mutex_lock(&mutex);
    bank_balance += transaction_amount;
    printf("Deposited: $%d, New Balance: $%d\n", transaction_amount, bank_balance);
    pthread_mutex_unlock(&mutex);
    pthread_exit(NULL);
}

void* withdraw(void* arg) {
    int transaction_amount = rand() % 100 + 1; // Withdraw between $1 and $100
    pthread_mutex_lock(&mutex);
    if (bank_balance >= transaction_amount) {
        bank_balance -= transaction_amount;
        printf("Withdrew: $%d, New Balance: $%d\n", transaction_amount, bank_balance);
    } else {
        printf("Failed to Withdraw: $%d, Insufficient Funds, Current Balance: $%d\n", transaction_amount, bank_balance);
    }
    pthread_mutex_unlock(&mutex);
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    pthread_mutex_init(&mutex, NULL);
    
    // Seed the random number generator
    srand(time(NULL));

    for (int i = 0; i < NUM_THREADS; i++) {
        if (i % 2 == 0) {
            // Even indexed thread - deposit
            pthread_create(&threads[i], NULL, deposit, NULL);
        } else {
            // Odd indexed thread - withdraw
            pthread_create(&threads[i], NULL, withdraw, NULL);
        }
    }
    
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Final Bank Balance: $%d\n", bank_balance);
    
    pthread_mutex_destroy(&mutex);
    return 0;
}