//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_NUM_CLIENTS 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int account_number;
    float balance;
} Client;

Client clients[MAX_NUM_CLIENTS];
int num_clients = 0;

void add_client(char* name, int account_number, float balance) {
    if (num_clients >= MAX_NUM_CLIENTS) {
        printf("Error: Cannot add more than %d clients.\n", MAX_NUM_CLIENTS);
        return;
    }
    strcpy(clients[num_clients].name, name);
    clients[num_clients].account_number = account_number;
    clients[num_clients].balance = balance;
    num_clients++;
}

void display_clients() {
    printf("List of clients:\n");
    for (int i = 0; i < num_clients; i++) {
        printf("Name: %s\nAccount Number: %d\nBalance: $%.2f\n\n", clients[i].name, clients[i].account_number, clients[i].balance);
    }
}

void deposit(int account_number, float amount) {
    for (int i = 0; i < num_clients; i++) {
        if (clients[i].account_number == account_number) {
            clients[i].balance += amount;
            printf("Deposit successful. New balance: $%.2f\n", clients[i].balance);
            return;
        }
    }
    printf("Error: Account not found.\n");
}

void withdraw(int account_number, float amount) {
    for (int i = 0; i < num_clients; i++) {
        if (clients[i].account_number == account_number) {
            if (clients[i].balance >= amount) {
                clients[i].balance -= amount;
                printf("Withdrawal successful. New balance: $%.2f\n", clients[i].balance);
                return;
            } else {
                printf("Error: Insufficient funds.\n");
            }
        }
    }
    printf("Error: Account not found.\n");
}

int main() {
    add_client("Sherlock Holmes", 12345, 1000.00);
    add_client("Dr. John Watson", 67890, 500.00);
    display_clients();

    deposit(12345, 200.00);
    withdraw(67890, 50.00);
    display_clients();

    return 0;
}