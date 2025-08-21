//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <semaphore.h>
#include <pthread.h>

#define MAX_CUSTOMERS 100
#define MAX_ACCOUNTS 1000
#define MIN_BALANCE 100

// Structure to represent a customer
typedef struct {
    int id;
    char name[50];
    int balance;
} customer_t;

// Structure to represent an account
typedef struct {
    int id;
    char name[50];
    int balance;
} account_t;

// Global variable to store the number of customers
int num_customers = 0;

// Global variable to store the number of accounts
int num_accounts = 0;

// Array to store the customers
customer_t customers[MAX_CUSTOMERS];

// Array to store the accounts
account_t accounts[MAX_ACCOUNTS];

// Semaphore to synchronize access to the accounts
sem_t accounts_sem;

// Function to create a new customer
void create_customer(int id, char name[50], int balance) {
    // Check if the customer already exists
    for (int i = 0; i < num_customers; i++) {
        if (customers[i].id == id) {
            printf("Customer already exists\n");
            return;
        }
    }

    // Allocate memory for the customer struct
    customers[num_customers].id = id;
    strcpy(customers[num_customers].name, name);
    customers[num_customers].balance = balance;

    // Increment the number of customers
    num_customers++;
}

// Function to create a new account
void create_account(int id, char name[50], int balance) {
    // Check if the account already exists
    for (int i = 0; i < num_accounts; i++) {
        if (accounts[i].id == id) {
            printf("Account already exists\n");
            return;
        }
    }

    // Allocate memory for the account struct
    accounts[num_accounts].id = id;
    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].balance = balance;

    // Increment the number of accounts
    num_accounts++;
}

// Function to deposit money into an account
void deposit(int account_id, int amount) {
    // Check if the account exists
    for (int i = 0; i < num_accounts; i++) {
        if (accounts[i].id == account_id) {
            // Check if the account has enough balance
            if (amount > accounts[i].balance) {
                printf("Insufficient balance\n");
                return;
            }

            // Update the balance
            accounts[i].balance += amount;

            // Print the updated balance
            printf("Balance updated to %d\n", accounts[i].balance);
            return;
        }
    }

    // Print an error message if the account does not exist
    printf("Account does not exist\n");
}

// Function to withdraw money from an account
void withdraw(int account_id, int amount) {
    // Check if the account exists
    for (int i = 0; i < num_accounts; i++) {
        if (accounts[i].id == account_id) {
            // Check if the account has enough balance
            if (amount > accounts[i].balance) {
                printf("Insufficient balance\n");
                return;
            }

            // Update the balance
            accounts[i].balance -= amount;

            // Print the updated balance
            printf("Balance updated to %d\n", accounts[i].balance);
            return;
        }
    }

    // Print an error message if the account does not exist
    printf("Account does not exist\n");
}

// Function to check the minimum balance requirement
int check_balance(int account_id) {
    // Check if the account exists
    for (int i = 0; i < num_accounts; i++) {
        if (accounts[i].id == account_id) {
            // Check if the balance is greater than or equal to the minimum balance
            if (accounts[i].balance >= MIN_BALANCE) {
                return 1;
            }
            return 0;
        }
    }

    // Print an error message if the account does not exist
    printf("Account does not exist\n");
}

// Function to run the banking system
void run_system() {
    // Create some customers and accounts
    create_customer(1, "John", 1000);
    create_customer(2, "Jane", 500);
    create_customer(3, "Bob", 2000);
    create_account(1, "Checking", 1000);
    create_account(2, "Saving", 500);
    create_account(3, "Loan", 2000);

    // Start a thread for each customer
    pthread_t threads[3];

    // Set up the semaphore for synchronizing access to the accounts
    sem_init(&accounts_sem, 0, 3);

    // Start the threads
    for (int i = 0; i < 3; i++) {
        pthread_create(&threads[i], NULL, deposit, &accounts[i]);
    }

    // Wait for the threads to finish
    for (int i = 0; i < 3; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the final balances for each account
    for (int i = 0; i < num_accounts; i++) {
        printf("Account %d has a balance of %d\n", accounts[i].id, accounts[i].balance);
    }
}

int main() {
    // Initialize the semaphore
    sem_init(&accounts_sem, 0, MAX_ACCOUNTS);

    // Start the banking system
    run_system();

    return 0;
}