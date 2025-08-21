//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_ACCOUNTS 10
#define NUM_THREADS 5

typedef struct {
    int id;
    int balance;
} Account;

Account accounts[NUM_ACCOUNTS];

sem_t account_mutex;

void init_accounts() {
    for (int i = 0; i < NUM_ACCOUNTS; i++) {
        accounts[i].id = i + 1;
        accounts[i].balance = 1000;
    }
}

void deposit(int account_id, int amount) {
    int index = account_id - 1;
    sem_wait(&account_mutex);
    accounts[index].balance += amount;
    printf("Deposit of %d made to account %d. New balance: %d\n", amount, account_id, accounts[index].balance);
    sem_post(&account_mutex);
}

void withdraw(int account_id, int amount) {
    int index = account_id - 1;
    sem_wait(&account_mutex);
    if (accounts[index].balance >= amount) {
        accounts[index].balance -= amount;
        printf("Withdrawal of %d made from account %d. New balance: %d\n", amount, account_id, accounts[index].balance);
    } else {
        printf("Insufficient funds in account %d\n", account_id);
    }
    sem_post(&account_mutex);
}

void* thread_func(void* arg) {
    int thread_id = *(int*) arg;
    int start_account = thread_id * NUM_ACCOUNTS / NUM_THREADS + 1;
    int end_account = (thread_id + 1) * NUM_ACCOUNTS / NUM_THREADS;

    for (int i = start_account; i <= end_account; i++) {
        deposit(i, 100);
        withdraw(i, 50);
    }

    return NULL;
}

int main() {
    init_accounts();
    sem_init(&account_mutex, 0, 1);

    pthread_t threads[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void*) &i);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}