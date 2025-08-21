//MISTRAL-7B DATASET v1.0 Category: Banking Record System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    int account_number;
    float balance;
} Customer;

typedef struct Node {
    Customer data;
    struct Node* next;
} Node;

Node* head = NULL;

void create_account(char* name, int account_number) {
    Node* new_node = (Node*) malloc(sizeof(Node));
    if (new_node == NULL) {
        printf("Insufficient memory!\n");
        return;
    }

    strcpy(new_node->data.name, name);
    new_node->data.account_number = account_number;
    new_node->data.balance = 0.0;
    new_node->next = head;
    head = new_node;

    printf("Account created for %s with account number %d.\n", name, account_number);
}

void deposit(int account_number, float amount) {
    Node* current = head;

    while (current != NULL) {
        if (current->data.account_number == account_number) {
            current->data.balance += amount;
            printf("Deposit successful. New balance: %.2f\n", current->data.balance);
            return;
        }
        current = current->next;
    }

    printf("Account not found.\n");
}

void withdraw(int account_number, float amount) {
    Node* current = head;

    while (current != NULL) {
        if (current->data.account_number == account_number) {
            if (current->data.balance >= amount) {
                current->data.balance -= amount;
                printf("Withdrawal successful. New balance: %.2f\n", current->data.balance);
                return;
            } else {
                printf("Insufficient balance.\n");
                return;
            }
        }
        current = current->next;
    }

    printf("Account not found.\n");
}

void search(char* name) {
    Node* current = head;

    while (current != NULL) {
        if (strcmp(current->data.name, name) == 0) {
            printf("Account details for %s:\n", name);
            printf("Account number: %d\n", current->data.account_number);
            printf("Balance: %.2f\n", current->data.balance);
            return;
        }
        current = current->next;
    }

    printf("Customer not found.\n");
}

int main() {
    create_account("Romeo Montague", 1);
    create_account("Juliet Capulet", 2);

    deposit(1, 1000.0);
    deposit(2, 2000.0);

    withdraw(1, 500.0);
    withdraw(2, 1500.0);

    search("Romeo Montague");
    search("Juliet Capulet");

    return 0;
}