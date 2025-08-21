//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_ACCOUNTS 3
#define NUM_THREADS 3
#define MAX_TRANSACTIONS 100

typedef struct {
    int account_id;
    char name[50];
    float balance;
} Account;

typedef struct {
    int thread_id;
    Account *account;
} ThreadData;

void *thread_func(void *data);

int main() {
    Account accounts[NUM_ACCOUNTS] = {
        {1, "Checking", 10000.0},
        {2, "Savings", 5000.0},
        {3, "Credit Card", 0.0}
    };

    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i + 1;
        thread_data[i].account = &accounts[i % NUM_ACCOUNTS];
        pthread_create(&threads[i], NULL, thread_func, &thread_data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}

void *thread_func(void *data) {
    ThreadData *thread_data = data;
    Account *account = thread_data->account;

    int thread_id = thread_data->thread_id;
    printf("Thread %d started\n", thread_id);

    for (int i = 0; i < MAX_TRANSACTIONS; i++) {
        float amount = rand() % 1000;
        if (amount > 0) {
            printf("Thread %d depositing %.2f into account %d\n", thread_id, amount, account->account_id);
            account->balance += amount;
        } else {
            printf("Thread %d withdrawing %.2f from account %d\n", thread_id, -amount, account->account_id);
            account->balance -= amount;
        }
    }

    printf("Thread %d finished\n", thread_id);
}