//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 1000
#define MAX_NAME_LENGTH 50
#define MAX_AMOUNT_LENGTH 10

typedef struct {
    int account_number;
    char name[MAX_NAME_LENGTH];
    float balance;
} Account;

typedef struct {
    int account_number_from;
    int account_number_to;
    char type[MAX_AMOUNT_LENGTH];
    float amount;
    char date[MAX_AMOUNT_LENGTH];
} Transaction;

int main() {
    int num_accounts, num_transactions;
    Account accounts[MAX_ACCOUNTS];
    Transaction transactions[MAX_TRANSACTIONS];

    // Initialize accounts and transactions arrays
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        accounts[i].account_number = -1;
        strcpy(accounts[i].name, "");
        accounts[i].balance = 0;
    }

    for (int i = 0; i < MAX_TRANSACTIONS; i++) {
        transactions[i].account_number_from = -1;
        transactions[i].account_number_to = -1;
        strcpy(transactions[i].type, "");
        transactions[i].amount = 0;
        strcpy(transactions[i].date, "");
    }

    printf("Enter number of accounts: ");
    scanf("%d", &num_accounts);

    for (int i = 0; i < num_accounts; i++) {
        printf("Enter account number: ");
        scanf("%d", &accounts[i].account_number);

        printf("Enter account holder's name: ");
        scanf("%s", accounts[i].name);

        printf("Enter initial balance: ");
        scanf("%f", &accounts[i].balance);
    }

    printf("Enter number of transactions: ");
    scanf("%d", &num_transactions);

    for (int i = 0; i < num_transactions; i++) {
        printf("Enter transaction type (deposit/withdrawal): ");
        scanf("%s", transactions[i].type);

        printf("Enter account number from: ");
        scanf("%d", &transactions[i].account_number_from);

        printf("Enter account number to: ");
        scanf("%d", &transactions[i].account_number_to);

        if (strcmp(transactions[i].type, "deposit") == 0) {
            printf("Enter deposit amount: ");
            scanf("%f", &transactions[i].amount);
        } else if (strcmp(transactions[i].type, "withdrawal") == 0) {
            printf("Enter withdrawal amount: ");
            scanf("%f", &transactions[i].amount);
        }

        strcpy(transactions[i].date, "");
    }

    return 0;
}