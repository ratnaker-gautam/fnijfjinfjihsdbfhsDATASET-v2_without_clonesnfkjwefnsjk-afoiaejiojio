//Gemma-7B DATASET v1.0 Category: Banking Record System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

#define MAX_TRANSACTIONS 10

typedef struct Transaction {
    char payee[20];
    char payer[20];
    int amount;
    char date[20];
} Transaction;

int main() {
    Transaction transactions[MAX_TRANSACTIONS];
    int numTransactions = 0;

    // Menu options
    printf("Welcome to the Great Bank of Olde\n");
    printf("1. Deposit\n");
    printf("2. Withdraw\n");
    printf("3. Transfer\n");
    printf("4. View Transactions\n");
    printf("Enter your choice: ");

    // Get user input
    int choice = scanf("%d", NULL);

    // Process user input
    switch (choice) {
        case 1:
            // Deposit
            printf("Enter the amount you want to deposit: ");
            int deposit = scanf("%d", NULL);
            transactions[numTransactions].amount = deposit;
            numTransactions++;
            break;
        case 2:
            // Withdraw
            printf("Enter the amount you want to withdraw: ");
            int withdraw = scanf("%d", NULL);
            if (withdraw > transactions[numTransactions - 1].amount) {
                printf("Error: Insufficient funds.\n");
            } else {
                transactions[numTransactions].amount = -withdraw;
                numTransactions++;
            }
            break;
        case 3:
            // Transfer
            printf("Enter the payee's name: ");
            scanf("%s", transactions[numTransactions].payee);
            printf("Enter the payer's name: ");
            scanf("%s", transactions[numTransactions].payer);
            printf("Enter the amount you want to transfer: ");
            int transfer = scanf("%d", NULL);
            if (transfer > transactions[numTransactions - 1].amount) {
                printf("Error: Insufficient funds.\n");
            } else {
                transactions[numTransactions].amount = -transfer;
                numTransactions++;
            }
            break;
        case 4:
            // View Transactions
            printf("Here is a list of your transactions:\n");
            for (int i = 0; i < numTransactions; i++) {
                printf("%s to %s for %d on %s\n", transactions[i].payer, transactions[i].payee, transactions[i].amount, transactions[i].date);
            }
            break;
        default:
            printf("Invalid choice.\n");
    }

    return 0;
}