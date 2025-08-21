//Falcon2-11B DATASET v1.0 Category: Banking Record System ; Style: multi-threaded
#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <string.h>

#define MAX_THREADS 10

pthread_mutex_t mutex;
pthread_cond_t cond;

struct account {
    char name[100];
    int balance;
    int id;
};

struct account accounts[MAX_THREADS];
int num_accounts;

void *deposit(void *arg) {
    int id = (int)arg;
    char name[100];
    struct account *account = &accounts[id];

    printf("Thread %d: Beginning deposit for %s\n", id, account->name);

    srand(time(NULL));
    int amount = rand() % 1000;
    account->balance += amount;

    pthread_mutex_lock(&mutex);
    account->id = num_accounts;
    num_accounts++;
    pthread_mutex_unlock(&mutex);

    printf("Thread %d: Successfully deposited %d for %s\n", id, amount, account->name);
    pthread_cond_signal(&cond);

    pthread_exit(NULL);
}

void *withdraw(void *arg) {
    int id = (int)arg;
    char name[100];
    struct account *account = &accounts[id];

    printf("Thread %d: Beginning withdrawal for %s\n", id, account->name);

    srand(time(NULL));
    int amount = rand() % account->balance;
    account->balance -= amount;

    pthread_mutex_lock(&mutex);
    account->id = num_accounts;
    num_accounts++;
    pthread_mutex_unlock(&mutex);

    printf("Thread %d: Successfully withdrew %d for %s\n", id, amount, account->name);
    pthread_cond_signal(&cond);

    pthread_exit(NULL);
}

int main() {
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&cond, NULL);

    for (int i = 0; i < MAX_THREADS; i++) {
        accounts[i].balance = 0;
        accounts[i].id = -1;
        accounts[i].name[0] = '\0';
    }

    int num_threads = 5;

    pthread_t deposit_thread[num_threads];
    pthread_t withdraw_thread[num_threads];

    for (int i = 0; i < num_threads; i++) {
        if (i < num_threads / 2) {
            pthread_create(&deposit_thread[i], NULL, deposit, (void *)i);
        } else {
            pthread_create(&withdraw_thread[i - num_threads / 2], NULL, withdraw, (void *)i);
        }
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(deposit_thread[i], NULL);
        pthread_join(withdraw_thread[i], NULL);
    }

    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond);

    for (int i = 0; i < num_threads; i++) {
        printf("Account %d: Balance = %d\n", accounts[i].id, accounts[i].balance);
    }

    return 0;
}