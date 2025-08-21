//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define MAX_ACCOUNT_NUM_LEN 10
#define MAX_NAME_LEN 50
#define MAX_BALANCE 1000000

typedef struct {
    char account_num[MAX_ACCOUNT_NUM_LEN];
    char name[MAX_NAME_LEN];
    float balance;
} Account;

int num_accounts = 0;
Account accounts[MAX_ACCOUNTS];

void create_account(char *account_num, char *name, float balance) {
    strcpy(accounts[num_accounts].account_num, account_num);
    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].balance = balance;
    num_accounts++;
}

void deposit(char *account_num, float amount) {
    int i;
    for (i = 0; i < num_accounts; i++) {
        if (strcmp(accounts[i].account_num, account_num) == 0) {
            accounts[i].balance += amount;
            break;
        }
    }
}

void withdraw(char *account_num, float amount) {
    int i;
    for (i = 0; i < num_accounts; i++) {
        if (strcmp(accounts[i].account_num, account_num) == 0) {
            if (amount > accounts[i].balance) {
                printf("Insufficient funds.\n");
            } else {
                accounts[i].balance -= amount;
            }
            break;
        }
    }
}

void check_balance(char *account_num) {
    int i;
    for (i = 0; i < num_accounts; i++) {
        if (strcmp(accounts[i].account_num, account_num) == 0) {
            printf("Account balance: $%.2f\n", accounts[i].balance);
            break;
        }
    }
}

int main() {
    create_account("1234567890", "John Doe", 1000.00);
    create_account("0987654321", "Jane Doe", 5000.00);

    deposit("1234567890", 2000.00);
    deposit("0987654321", 1000.00);

    check_balance("1234567890");
    check_balance("0987654321");

    withdraw("1234567890", 500.00);
    withdraw("0987654321", 2000.00);

    check_balance("1234567890");
    check_balance("0987654321");

    return 0;
}