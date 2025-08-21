//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TRANSACTIONS 100

typedef struct {
    char description[50];
    float amount;
    char type; // 'I' for income, 'E' for expense
} transaction_t;

int main() {
    int num_transactions = 0;
    transaction_t transactions[MAX_TRANSACTIONS];

    printf("\n\n\t*** Welcome to your Retro Personal Finance Planner! ***\n\n");

    while (1) {
        printf("\n\n\t1. Add a transaction\n");
        printf("\t2. List transactions\n");
        printf("\t3. Calculate balance\n");
        printf("\t4. Quit\n\n");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (num_transactions == MAX_TRANSACTIONS) {
                    printf("\n\tError: You have reached the maximum number of transactions.\n");
                } else {
                    printf("\nEnter a description for the transaction: ");
                    scanf(" %[^\n]", transactions[num_transactions].description);

                    printf("\nEnter the amount of the transaction: ");
                    scanf(" %f", &transactions[num_transactions].amount);

                    printf("\nEnter the type of transaction (I for income, E for expense): ");
                    scanf(" %c", &transactions[num_transactions].type);

                    num_transactions++;
                }
                break;
            case 2:
                if (num_transactions == 0) {
                    printf("\n\tNo transactions to list.\n");
                } else {
                    printf("\n\tTransactions:\n");
                    for (int i = 0; i < num_transactions; i++) {
                        printf("\t%s\t%.2f\t%c\n", transactions[i].description, transactions[i].amount,
                               transactions[i].type);
                    }
                }
                break;
            case 3:
                float balance = 0;
                for (int i = 0; i < num_transactions; i++) {
                    if (transactions[i].type == 'I') {
                        balance += transactions[i].amount;
                    } else if (transactions[i].type == 'E') {
                        balance -= transactions[i].amount;
                    }
                }
                printf("\n\tYour current balance is: %.2f\n", balance);
                break;
            case 4:
                printf("\n\tThank you for using the Retro Personal Finance Planner!\n");
                return 0;
            default:
                printf("\n\tInvalid choice. Please enter a number between 1 and 4.\n");
        }
    }

    return 0;
}