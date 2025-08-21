//Gemma-7B DATASET v1.0 Category: Banking Record System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

// Define the structure of a bank record
typedef struct bank_record {
    char name[50];
    int account_number;
    double balance;
} bank_record;

// Define the mutex for the bank record
pthread_mutex_t bank_record_mutex;

// Function to deposit money into a bank record
void deposit(bank_record *record, double amount) {
    pthread_mutex_lock(&bank_record_mutex);
    record->balance += amount;
    pthread_mutex_unlock(&bank_record_mutex);
}

// Function to withdraw money from a bank record
void withdraw(bank_record *record, double amount) {
    pthread_mutex_lock(&bank_record_mutex);
    if (amount <= record->balance) {
        record->balance -= amount;
    } else {
        printf("Insufficient funds\n");
    }
    pthread_mutex_unlock(&bank_record_mutex);
}

// Main function
int main() {
    // Create a bank record
    bank_record record;
    record.account_number = 123456;
    record.balance = 1000.0;

    // Deposit money into the bank record
    deposit(&record, 500.0);

    // Withdraw money from the bank record
    withdraw(&record, 200.0);

    // Print the bank record balance
    printf("Balance: %f\n", record.balance);

    return 0;
}