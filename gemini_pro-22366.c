//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

// Define the bank account structure
typedef struct bank_account {
  int account_number;
  double balance;
  pthread_mutex_t lock;
} bank_account;

// Initialize the bank accounts
bank_account accounts[100];

// Create a mutex to protect the shared data
pthread_mutex_t accounts_lock;

// Thread function to perform a transaction
void* transaction(void* arg) {
  // Get the account number and amount from the argument
  int account_number = *(int*)arg;
  double amount = *(double*)(arg + sizeof(int));

  // Lock the account
  pthread_mutex_lock(&accounts[account_number].lock);

  // Check if the account has enough balance
  if (accounts[account_number].balance < amount) {
    printf("Insufficient funds in account %d\n", account_number);
  } else {
    // Withdraw the amount from the account
    accounts[account_number].balance -= amount;

    // Print the transaction details
    printf("Withdrew %lf from account %d\n", amount, account_number);
  }

  // Unlock the account
  pthread_mutex_unlock(&accounts[account_number].lock);

  return NULL;
}

int main() {
  // Initialize the accounts
  for (int i = 0; i < 100; i++) {
    accounts[i].account_number = i;
    accounts[i].balance = 1000.0;
    pthread_mutex_init(&accounts[i].lock, NULL);
  }

  // Initialize the accounts lock
  pthread_mutex_init(&accounts_lock, NULL);

  // Create threads to perform transactions
  pthread_t threads[100];
  for (int i = 0; i < 100; i++) {
    int* arg = malloc(sizeof(int) + sizeof(double));
    *arg = i;
    *(arg + sizeof(int)) = 100.0;
    pthread_create(&threads[i], NULL, transaction, arg);
  }

  // Join the threads
  for (int i = 0; i < 100; i++) {
    pthread_join(threads[i], NULL);
  }

  // Print the final balances
  for (int i = 0; i < 100; i++) {
    printf("Account %d: %lf\n", i, accounts[i].balance);
  }

  // Destroy the locks
  for (int i = 0; i < 100; i++) {
    pthread_mutex_destroy(&accounts[i].lock);
  }
  pthread_mutex_destroy(&accounts_lock);

  return 0;
}