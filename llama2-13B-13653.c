//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ACCOUNTS 100
#define MAX_DEPOSIT 10000
#define MAX_WITHDRAW 5000

typedef struct {
    char name[50];
    int account_number;
    double balance;
} customer_t;

typedef struct {
    char account_number[5];
    double balance;
} account_t;

int main() {
    // Initialize array of customer structures
    customer_t customers[MAX_ACCOUNTS];
    int i;

    // Initialize array of account structures
    account_t accounts[MAX_ACCOUNTS];

    // Set up random customer and account data
    for (i = 0; i < MAX_ACCOUNTS; i++) {
        customers[i].name[0] = 'A' + (rand() % 26);
        customers[i].account_number = (rand() % 1000) + 1;
        customers[i].balance = (double)rand() / RAND_MAX * 10000;

        accounts[i].account_number[0] = customers[i].account_number;
        accounts[i].balance = customers[i].balance;
    }

    // Print initial account balances
    for (i = 0; i < MAX_ACCOUNTS; i++) {
        printf("%d: %f\n", accounts[i].account_number, accounts[i].balance);
    }

    // Main simulation loop
    for (i = 0; i < 1000; i++) {
        // Deposit money into accounts
        for (int j = 0; j < MAX_ACCOUNTS; j++) {
            if (rand() % 2) {
                accounts[j].balance += (double)rand() / RAND_MAX * 100;
                printf("%d: %f + %f = %f\n", accounts[j].account_number,
                       accounts[j].balance, (double)rand() / RAND_MAX * 100,
                       accounts[j].balance + (double)rand() / RAND_MAX * 100);
            }
        }

        // Withdraw money from accounts
        for (int j = 0; j < MAX_ACCOUNTS; j++) {
            if (rand() % 2) {
                accounts[j].balance -= (double)rand() / RAND_MAX * 100;
                printf("%d: %f - %f = %f\n", accounts[j].account_number,
                       accounts[j].balance, (double)rand() / RAND_MAX * 100,
                       accounts[j].balance - (double)rand() / RAND_MAX * 100);
            }
        }
    }

    // Print final account balances
    for (i = 0; i < MAX_ACCOUNTS; i++) {
        printf("%d: %f\n", accounts[i].account_number, accounts[i].balance);
    }

    return 0;
}