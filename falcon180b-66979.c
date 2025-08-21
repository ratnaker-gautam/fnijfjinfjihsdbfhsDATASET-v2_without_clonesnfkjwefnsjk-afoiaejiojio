//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 5
#define MAX_ACCOUNTS 100

typedef struct account {
    int account_number;
    float balance;
} Account;

Account accounts[MAX_ACCOUNTS];
pthread_mutex_t account_mutex = PTHREAD_MUTEX_INITIALIZER;

void *deposit_thread(void *arg) {
    int i = *(int *) arg;
    Account *account = &accounts[i];

    while (1) {
        pthread_mutex_lock(&account_mutex);
        if (account->balance >= 1000) {
            printf("Account %d has reached the deposit limit.\n", i);
            break;
        }
        account->balance += 50;
        printf("Deposited $50 into account %d. New balance: $%.2f\n", i, account->balance);
        pthread_mutex_unlock(&account_mutex);
        sleep(1);
    }

    return NULL;
}

void *withdraw_thread(void *arg) {
    int i = *(int *) arg;
    Account *account = &accounts[i];

    while (1) {
        pthread_mutex_lock(&account_mutex);
        if (account->balance <= 0) {
            printf("Account %d has insufficient funds.\n", i);
            break;
        }
        account->balance -= 25;
        printf("Withdrew $25 from account %d. New balance: $%.2f\n", i, account->balance);
        pthread_mutex_unlock(&account_mutex);
        sleep(1);
    }

    return NULL;
}

int main() {
    int i;
    pthread_t threads[NUM_THREADS];

    srand(time(NULL));

    for (i = 0; i < MAX_ACCOUNTS; i++) {
        accounts[i].account_number = i;
        accounts[i].balance = rand() % 1000;
    }

    for (i = 0; i < NUM_THREADS; i++) {
        int account_number = rand() % MAX_ACCOUNTS;
        if (i % 2 == 0) {
            pthread_create(&threads[i], NULL, deposit_thread, &account_number);
        } else {
            pthread_create(&threads[i], NULL, withdraw_thread, &account_number);
        }
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}