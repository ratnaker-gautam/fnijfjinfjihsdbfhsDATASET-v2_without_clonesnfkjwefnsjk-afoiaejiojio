//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    char category[50];
    double amount;
} Transaction;

Transaction* createTransaction(char* name, char* category, double amount) {
    Transaction* transaction = (Transaction*)malloc(sizeof(Transaction));
    strcpy(transaction->name, name);
    strcpy(transaction->category, category);
    transaction->amount = amount;
    return transaction;
}

void printTransaction(Transaction* transaction) {
    printf("Name: %s\n", transaction->name);
    printf("Category: %s\n", transaction->category);
    printf("Amount: $%.2f\n\n", transaction->amount);
}

int main() {
    Transaction* transactions[100];
    int numTransactions = 0;

    printf("Welcome to the Personal Finance Planner!\n");
    while (1) {
        printf("\n");
        printf("1. Add transaction\n");
        printf("2. View transactions\n");
        printf("3. Exit\n");
        printf("\n");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char name[50];
            char category[50];
            double amount;

            printf("Enter name: ");
            scanf("%s", name);
            printf("Enter category: ");
            scanf("%s", category);
            printf("Enter amount: ");
            scanf("%lf", &amount);

            transactions[numTransactions] = createTransaction(name, category, amount);
            numTransactions++;
            printf("\nTransaction added successfully!\n");
            break;

        case 2:
            if (numTransactions == 0) {
                printf("\nNo transactions yet.\n");
            } else {
                printf("\nTransactions:\n");
                for (int i = 0; i < numTransactions; i++) {
                    printTransaction(transactions[i]);
                }
            }
            break;

        case 3:
            printf("\nExiting...\n");
            exit(0);

        default:
            printf("\nInvalid choice.\n");
        }
    }

    return 0;
}