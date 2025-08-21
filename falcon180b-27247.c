//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_ACCOUNTS 10
#define NUM_THREADS 5

typedef struct {
    int id;
    double balance;
} Account;

Account accounts[NUM_ACCOUNTS];

void *deposit(void *arg) {
    int id = *(int *) arg;
    for (int i = 0; i < NUM_ACCOUNTS; i++) {
        if (accounts[i].id == id) {
            accounts[i].balance += 100.0;
            printf("Deposit of $100.00 made to account %d\n", id);
            break;
        }
    }
    pthread_exit(0);
}

void *withdraw(void *arg) {
    int id = *(int *) arg;
    for (int i = 0; i < NUM_ACCOUNTS; i++) {
        if (accounts[i].id == id) {
            if (accounts[i].balance >= 50.0) {
                accounts[i].balance -= 50.0;
                printf("Withdrawal of $50.00 made from account %d\n", id);
            } else {
                printf("Insufficient funds in account %d\n", id);
            }
            break;
        }
    }
    pthread_exit(0);
}

int main() {
    int i;
    pthread_t threads[NUM_THREADS];

    // Initialize accounts
    for (i = 0; i < NUM_ACCOUNTS; i++) {
        accounts[i].id = i + 1;
        accounts[i].balance = 1000.0;
    }

    // Create threads
    for (i = 0; i < NUM_THREADS; i++) {
        int id = i + 1;
        pthread_create(&threads[i], NULL, deposit, &id);
        pthread_create(&threads[i], NULL, withdraw, &id);
    }

    // Join threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}