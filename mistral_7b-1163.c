//MISTRAL-7B DATASET v1.0 Category: Personal Finance Planner ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Transaction {
    char description[50];
    float amount;
    struct Transaction *next;
} Transaction;

void add_transaction(Transaction **head, char *description, float amount);
float calculate_balance(Transaction *head);

int main() {
    Transaction *head = NULL;
    int choice, flag = 1;
    char description[50];
    float amount;

    while (flag) {
        printf("\n1. Add Transaction\n");
        printf("2. Display Transactions\n");
        printf("3. Calculate Balance\n");
        printf("4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter Transaction Description: ");
                scanf("%s", description);
                printf("Enter Transaction Amount: ");
                scanf("%f", &amount);
                add_transaction(&head, description, amount);
                break;

            case 2:
                display_transactions(head);
                break;

            case 3:
                printf("Balance: %.2f\n", calculate_balance(head));
                break;

            case 4:
                flag = 0;
                break;

            default:
                printf("Invalid Option!\n");
        }
    }

    free(head);
    return 0;
}

void add_transaction(Transaction **head, char *description, float amount) {
    Transaction *new_transaction = (Transaction *)malloc(sizeof(Transaction));

    if (new_transaction == NULL) {
        printf("Memory Allocation Failed!\n");
        exit(EXIT_FAILURE);
    }

    strcpy(new_transaction->description, description);
    new_transaction->amount = amount;
    new_transaction->next = *head;

    *head = new_transaction;
}

float calculate_balance(Transaction *head) {
    Transaction *current = head;
    float balance = 0;

    while (current != NULL) {
        balance += current->amount;
        current = current->next;
    }

    return balance;
}

void display_transactions(Transaction *head) {
    Transaction *current = head;

    while (current != NULL) {
        printf("\nDescription: %s", current->description);
        printf("\nAmount: %.2f", current->amount);
        current = current->next;
    }
}