//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 5
#define INITIAL_BALANCE 1000
#define NUM_OPERATIONS 10

// Bank account structure
typedef struct {
    int balance;
    pthread_mutex_t lock;
} BankAccount;

// Function prototypes
void* deposit(void* arg);
void* withdraw(void* arg);
void print_balance(BankAccount* account);

// Global bank account
BankAccount account;

int main() {
    // Initialize bank account
    account.balance = INITIAL_BALANCE;
    pthread_mutex_init(&account.lock, NULL);
    
    pthread_t threads[NUM_THREADS];
    int i;

    // Create deposit threads
    for (i = 0; i < NUM_THREADS / 2; i++) {
        if (pthread_create(&threads[i], NULL, deposit, (void*)&account) != 0) {
            perror("Failed to create deposit thread");
            exit(EXIT_FAILURE);
        }
    }

    // Create withdrawal threads
    for (i = NUM_THREADS / 2; i < NUM_THREADS; i++) {
        if (pthread_create(&threads[i], NULL, withdraw, (void*)&account) != 0) {
            perror("Failed to create withdraw thread");
            exit(EXIT_FAILURE);
        }
    }

    // Join threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print final balance
    print_balance(&account);
    
    // Clean up
    pthread_mutex_destroy(&account.lock);
    return 0;
}

// Function to simulate depositing money into the account
void* deposit(void* arg) {
    BankAccount* account = (BankAccount*)arg;
    for (int i = 0; i < NUM_OPERATIONS; i++) {
        pthread_mutex_lock(&account->lock);
        int deposit_amount = rand() % 100 + 1; // Random amount between 1 and 100
        account->balance += deposit_amount;
        printf("Deposited: $%d\t New Balance: $%d\n", deposit_amount, account->balance);
        pthread_mutex_unlock(&account->lock);
        usleep(100000); // Sleep for 100 milliseconds
    }
    return NULL;
}

// Function to simulate withdrawing money from the account
void* withdraw(void* arg) {
    BankAccount* account = (BankAccount*)arg;
    for (int i = 0; i < NUM_OPERATIONS; i++) {
        pthread_mutex_lock(&account->lock);
        int withdraw_amount = rand() % 100 + 1; // Random amount between 1 and 100
        if (account->balance >= withdraw_amount) {
            account->balance -= withdraw_amount;
            printf("Withdrew: $%d\t New Balance: $%d\n", withdraw_amount, account->balance);
        } else {
            printf("Attempted to withdraw: $%d\t Insufficient funds. Current Balance: $%d\n", withdraw_amount, account->balance);
        }
        pthread_mutex_unlock(&account->lock);
        usleep(100000); // Sleep for 100 milliseconds
    }
    return NULL;
}

// Function to print the current balance of the account
void print_balance(BankAccount* account) {
    pthread_mutex_lock(&account->lock);
    printf("Final Balance: $%d\n", account->balance);
    pthread_mutex_unlock(&account->lock);
}