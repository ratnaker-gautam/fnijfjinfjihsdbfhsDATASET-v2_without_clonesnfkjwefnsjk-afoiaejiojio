//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_ACCOUNTS 10
#define NUM_THREADS 5

typedef struct {
    int account_number;
    char name[50];
    double balance;
    pthread_mutex_t lock;
} Account;

Account accounts[NUM_ACCOUNTS];

void init_accounts() {
    int i;
    for (i = 0; i < NUM_ACCOUNTS; i++) {
        accounts[i].account_number = i + 1;
        sprintf(accounts[i].name, "Account %d", i + 1);
        accounts[i].balance = 0.0;
        pthread_mutex_init(&accounts[i].lock, NULL);
    }
}

void *deposit_thread(void *arg) {
    int account_number = *(int *) arg;
    double amount = 100.0;

    Account *account = &accounts[account_number - 1];

    pthread_mutex_lock(&account->lock);
    account->balance += amount;
    printf("Deposit of $%.2f made to Account %d\n", amount, account_number);
    pthread_mutex_unlock(&account->lock);

    return NULL;
}

void *withdraw_thread(void *arg) {
    int account_number = *(int *) arg;
    double amount = 50.0;

    Account *account = &accounts[account_number - 1];

    pthread_mutex_lock(&account->lock);
    if (account->balance >= amount) {
        account->balance -= amount;
        printf("Withdrawal of $%.2f made from Account %d\n", amount, account_number);
    } else {
        printf("Insufficient funds in Account %d\n", account_number);
    }
    pthread_mutex_unlock(&account->lock);

    return NULL;
}

int main() {
    int i;
    pthread_t threads[NUM_THREADS];

    init_accounts();

    for (i = 0; i < NUM_THREADS; i++) {
        int account_number = rand() % NUM_ACCOUNTS + 1;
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