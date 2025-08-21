//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_ACCOUNTS 10
#define NUM_THREADS 5

typedef struct {
    int account_number;
    double balance;
    pthread_mutex_t mutex;
} Account;

Account accounts[NUM_ACCOUNTS];

void init_accounts() {
    for (int i = 0; i < NUM_ACCOUNTS; i++) {
        accounts[i].account_number = i + 1;
        accounts[i].balance = 1000.0;
        pthread_mutex_init(&accounts[i].mutex, NULL);
    }
}

void deposit(int account_number, double amount) {
    pthread_mutex_lock(&accounts[account_number - 1].mutex);
    accounts[account_number - 1].balance += amount;
    printf("Deposit of %.2f made to account %d. New balance is %.2f.\n", amount, account_number, accounts[account_number - 1].balance);
    pthread_mutex_unlock(&accounts[account_number - 1].mutex);
}

void withdraw(int account_number, double amount) {
    pthread_mutex_lock(&accounts[account_number - 1].mutex);
    if (accounts[account_number - 1].balance >= amount) {
        accounts[account_number - 1].balance -= amount;
        printf("Withdrawal of %.2f made from account %d. New balance is %.2f.\n", amount, account_number, accounts[account_number - 1].balance);
    } else {
        printf("Insufficient funds in account %d.\n", account_number);
    }
    pthread_mutex_unlock(&accounts[account_number - 1].mutex);
}

void* thread_func(void* arg) {
    int thread_id = *((int*) arg);
    int num_transactions = rand() % 10 + 1;

    for (int i = 0; i < num_transactions; i++) {
        int account_number = rand() % NUM_ACCOUNTS + 1;
        double amount = rand() % 1000;

        if (rand() % 2 == 0) {
            deposit(account_number, amount);
        } else {
            withdraw(account_number, amount);
        }
    }

    return NULL;
}

int main() {
    srand(time(NULL));
    init_accounts();

    pthread_t threads[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void*) &i);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}