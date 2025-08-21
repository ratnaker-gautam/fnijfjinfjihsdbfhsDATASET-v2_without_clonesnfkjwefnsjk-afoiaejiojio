//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ACCOUNTS 100
#define MIN_DEPOSIT 1000
#define MAX_WITHDRAWAL 5000

typedef struct {
    char name[50];
    int account_number;
    double balance;
} account_t;

account_t accounts[MAX_ACCOUNTS];
int num_accounts = 0;

void init_accounts();
void deposit(double amount);
void withdraw(double amount);
void check_balance();

int main() {
    srand(time(NULL));

    init_accounts();

    while (1) {
        printf("Welcome to the banking system!\n");
        printf("Enter the number of the account you want to access: ");
        int account_number = scanf("%d", "%*[^\n]");

        if (account_number > 0 && account_number <= MAX_ACCOUNTS) {
            check_balance();
            switch (account_number) {
                case 1:
                    deposit(5000);
                    break;
                case 2:
                    withdraw(3000);
                    break;
                case 3:
                    deposit(2000);
                    break;
                default:
                    printf("Invalid account number\n");
                    break;
            }
        } else {
            printf("Invalid input\n");
        }
    }

    return 0;
}

void init_accounts() {
    int i;
    for (i = 0; i < MAX_ACCOUNTS; i++) {
        accounts[i].balance = 0;
    }
}

void deposit(double amount) {
    int i;
    for (i = 0; i < MAX_ACCOUNTS; i++) {
        if (amount > accounts[i].balance) {
            accounts[i].balance = amount;
            break;
        }
    }
}

void withdraw(double amount) {
    int i;
    for (i = 0; i < MAX_ACCOUNTS; i++) {
        if (amount > accounts[i].balance) {
            printf("Insufficient funds\n");
            break;
        }
        accounts[i].balance -= amount;
    }
}

void check_balance() {
    int i;
    for (i = 0; i < MAX_ACCOUNTS; i++) {
        printf("Account %d: %f\n", i + 1, accounts[i].balance);
    }
}