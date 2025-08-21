//Falcon2-11B DATASET v1.0 Category: Banking Record System ; Style: multi-threaded
#include <stdio.h>
#include <pthread.h>

// global variables
int account_numbers[100]; // accounts
int account_balances[100]; // balances
int current_account_number = 0; // current account number

// function to create new account
void* create_account(void* arg) {
    int account_number = (int)arg;
    
    // create a new account
    account_numbers[account_number] = current_account_number;
    account_balances[account_number] = 0;
    
    printf("Account %d created.\n", account_number);
    
    // increment the current account number
    current_account_number++;
    
    pthread_exit(NULL);
}

// function to deposit money
void* deposit(void* arg) {
    int account_number = (int)arg;
    int amount = *(int*)arg;
    
    // deposit the amount into the account
    account_balances[account_number] += amount;
    
    printf("Deposited %d into account %d.\n", amount, account_number);
    
    // decrement the current account number
    current_account_number--;
    
    pthread_exit(NULL);
}

// function to withdraw money
void* withdraw(void* arg) {
    int account_number = (int)arg;
    int amount = *(int*)arg;
    
    // withdraw the amount from the account
    if (account_balances[account_number] >= amount) {
        account_balances[account_number] -= amount;
        printf("Withdrew %d from account %d.\n", amount, account_number);
    } else {
        printf("Insufficient funds.\n");
    }
    
    pthread_exit(NULL);
}

// function to check balance
void* check_balance(void* arg) {
    int account_number = (int)arg;
    
    printf("Balance of account %d is %d.\n", account_number, account_balances[account_number]);
    
    pthread_exit(NULL);
}

int main() {
    // initialize the global variables
    for (int i = 0; i < 100; i++) {
        account_numbers[i] = -1;
        account_balances[i] = 0;
    }
    
    // create a new account
    pthread_t create_thread;
    pthread_create(&create_thread, NULL, create_account, 1);
    
    // deposit money into the account
    pthread_t deposit_thread;
    pthread_create(&deposit_thread, NULL, deposit, 2);
    
    // check the balance of the account
    pthread_t check_balance_thread;
    pthread_create(&check_balance_thread, NULL, check_balance, 1);
    
    // wait for all threads to finish
    pthread_join(create_thread, NULL);
    pthread_join(deposit_thread, NULL);
    pthread_join(check_balance_thread, NULL);
    
    // print the account number and balance
    printf("Account number: %d\n", account_numbers[1]);
    printf("Balance: %d\n", account_balances[1]);
    
    return 0;
}