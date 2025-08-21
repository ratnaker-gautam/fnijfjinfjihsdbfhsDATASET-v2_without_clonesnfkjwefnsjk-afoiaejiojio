//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 10
#define MAX_TRANSACTIONS 100

typedef struct {
    char name[50];
    double balance;
} Account;

typedef struct {
    char description[100];
    double amount;
    int account_index;
} Transaction;

int main() {
    int num_accounts, num_transactions;
    Account accounts[MAX_ACCOUNTS];
    Transaction transactions[MAX_TRANSACTIONS];
    char choice;
    int account_index;
    int transaction_index;

    // Initialize accounts
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        accounts[i].balance = 0.0;
    }

    // Initialize transactions
    for (int i = 0; i < MAX_TRANSACTIONS; i++) {
        transactions[i].amount = 0.0;
    }

    do {
        printf("\nPersonal Finance Planner\n");
        printf("1. Create Account\n2. Deposit\n3. Withdraw\n4. Transfer\n5. View Transactions\n6. Exit\n");
        printf("Enter your choice: ");
        scanf("%c", &choice);

        switch (choice) {
        case '1':
            printf("Enter account name: ");
            scanf("%s", accounts[num_accounts].name);
            num_accounts++;
            break;
        case '2':
            printf("Enter account name: ");
            scanf("%s", accounts[num_accounts].name);
            num_accounts++;
            printf("Enter deposit amount: ");
            scanf("%lf", &accounts[num_accounts-1].balance);
            break;
        case '3':
            printf("Enter account name: ");
            scanf("%s", accounts[num_accounts].name);
            num_accounts++;
            printf("Enter withdrawal amount: ");
            scanf("%lf", &accounts[num_accounts-1].balance);
            break;
        case '4':
            printf("Enter source account name: ");
            scanf("%s", accounts[account_index].name);
            printf("Enter destination account name: ");
            scanf("%s", accounts[transaction_index].name);
            printf("Enter transfer amount: ");
            scanf("%lf", &transactions[num_transactions].amount);
            transactions[num_transactions].account_index = account_index;
            num_transactions++;
            break;
        case '5':
            printf("\nTransactions:\n");
            for (int i = 0; i < num_transactions; i++) {
                printf("%s -> %s: $%.2f\n", accounts[transactions[i].account_index].name, accounts[i+1].name, transactions[i].amount);
            }
            break;
        case '6':
            exit(0);
        default:
            printf("Invalid choice\n");
        }
    } while (choice!= '6');

    return 0;
}