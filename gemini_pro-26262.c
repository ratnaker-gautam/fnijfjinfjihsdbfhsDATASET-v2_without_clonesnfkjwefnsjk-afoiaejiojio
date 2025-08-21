//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_USERS 10
#define MAX_ACCOUNTS 100

typedef struct {
    int id;
    char name[32];
    double balance;
    pthread_t thread;
    sem_t semaphore;
} user_t;

typedef struct {
    int id;
    int user_id;
    double amount;
    pthread_mutex_t mutex;
} transaction_t;

user_t users[MAX_USERS];
transaction_t transactions[MAX_ACCOUNTS];
int num_users = 0;
int num_transactions = 0;

void* user_thread(void* arg) {
    user_t* user = (user_t*)arg;
    while (1) {
        // Wait for the user's semaphore
        sem_wait(&user->semaphore);

        // Generate a random transaction
        transaction_t transaction;
        transaction.id = num_transactions++;
        transaction.user_id = user->id;
        transaction.amount = (double)rand() / RAND_MAX * 1000;

        // Lock the transaction mutex
        pthread_mutex_lock(&transaction.mutex);

        // Update the user's balance
        user->balance += transaction.amount;

        // Unlock the transaction mutex
        pthread_mutex_unlock(&transaction.mutex);

        // Print the transaction
        printf("Transaction %d: User %d transferred $%.2f to account %d\n", transaction.id, transaction.user_id, transaction.amount, transaction.id);
    }

    return NULL;
}

int main() {
    // Initialize the users
    for (int i = 0; i < MAX_USERS; i++) {
        users[i].id = i;
        sprintf(users[i].name, "User %d", i);
        users[i].balance = 0;
        sem_init(&users[i].semaphore, 0, 0);
    }

    // Start the user threads
    for (int i = 0; i < MAX_USERS; i++) {
        pthread_create(&users[i].thread, NULL, user_thread, &users[i]);
    }

    // Generate a random number of transactions
    int num_transactions = rand() % 1000;

    // Create the transactions
    for (int i = 0; i < num_transactions; i++) {
        transactions[i].id = i;
        transactions[i].user_id = rand() % MAX_USERS;
        transactions[i].amount = (double)rand() / RAND_MAX * 1000;
        pthread_mutex_init(&transactions[i].mutex, NULL);
    }

    // Wait for the user threads to finish
    for (int i = 0; i < MAX_USERS; i++) {
        pthread_join(users[i].thread, NULL);
    }

    // Print the final balances
    for (int i = 0; i < MAX_USERS; i++) {
        printf("User %d: $%.2f\n", users[i].id, users[i].balance);
    }

    return 0;
}