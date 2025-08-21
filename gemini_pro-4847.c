//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

// Bank account structure
struct account {
    int balance;
    sem_t lock;
};

// Initialize a bank account
void init_account(struct account *account) {
    account->balance = 0;
    sem_init(&account->lock, 0, 1);
}

// Deposit money into a bank account
void deposit(struct account *account, int amount) {
    sem_wait(&account->lock);
    account->balance += amount;
    sem_post(&account->lock);
}

// Withdraw money from a bank account
void withdraw(struct account *account, int amount) {
    sem_wait(&account->lock);
    if (account->balance >= amount) {
        account->balance -= amount;
    }
    sem_post(&account->lock);
}

// Get the balance of a bank account
int get_balance(struct account *account) {
    sem_wait(&account->lock);
    int balance = account->balance;
    sem_post(&account->lock);
    return balance;
}

// Thread function to simulate a customer
void *customer(void *arg) {
    struct account *account = (struct account *)arg;

    for (int i = 0; i < 1000; i++) {
        // Randomly deposit or withdraw money
        int amount = rand() % 100;
        if (rand() % 2 == 0) {
            deposit(account, amount);
        } else {
            withdraw(account, amount);
        }
    }

    return NULL;
}

int main() {
    // Initialize a bank account
    struct account account;
    init_account(&account);

    // Create customer threads
    pthread_t customers[10];
    for (int i = 0; i < 10; i++) {
        pthread_create(&customers[i], NULL, customer, &account);
    }

    // Join customer threads
    for (int i = 0; i < 10; i++) {
        pthread_join(customers[i], NULL);
    }

    // Print the final balance
    printf("Final balance: %d\n", get_balance(&account));

    return 0;
}