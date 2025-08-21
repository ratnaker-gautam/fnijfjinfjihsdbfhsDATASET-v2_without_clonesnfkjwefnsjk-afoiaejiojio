//MISTRAL-7B DATASET v1.0 Category: Banking Record System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CLIENTS 100
#define MAX_TRANSACTIONS 50

typedef struct {
    char name[50];
    int account_number;
    float balance;
} Client;

typedef struct {
    int transaction_number;
    int client_index;
    float amount;
    char description[100];
} Transaction;

Client clients[MAX_CLIENTS];
Transaction transactions[MAX_TRANSACTIONS];
int num_clients = 0;
int num_transactions = 0;

void add_client(const char* name, int account_number) {
    if (num_clients >= MAX_CLIENTS) {
        printf("Error: Max number of clients reached.\n");
        return;
    }
    strcpy(clients[num_clients].name, name);
    clients[num_clients].account_number = account_number;
    clients[num_clients++].balance = 0.0f;
}

void add_transaction(int client_index, float amount, const char* description) {
    if (num_transactions >= MAX_TRANSACTIONS) {
        printf("Error: Max number of transactions reached.\n");
        return;
    }
    transactions[num_transactions].transaction_number = num_transactions + 1;
    transactions[num_transactions].client_index = client_index;
    transactions[num_transactions].amount = amount;
    strcpy(transactions[num_transactions].description, description);
    clients[client_index].balance += amount;
    num_transactions++;
}

void print_client(int client_index) {
    printf("Client %d:\n", client_index + 1);
    printf("Name: %s\n", clients[client_index].name);
    printf("Account Number: %d\n", clients[client_index].account_number);
    printf("Balance: %.2f\n", clients[client_index].balance);
    printf("Transactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        if (clients[i].account_number == clients[client_index].account_number) {
            printf("\t%d. %.2f %s\n", transactions[i].transaction_number, transactions[i].amount, transactions[i].description);
        }
    }
}

void print_all_clients() {
    printf("Client List:\n");
    for (int i = 0; i < num_clients; i++) {
        print_client(i);
        printf("\n");
    }
}

int main() {
    add_client("John Doe", 123456);
    add_client("Jane Doe", 789101);

    add_transaction(0, 100.0f, "Deposit");
    add_transaction(1, -50.0f, "Withdrawal");

    print_client(0);
    print_client(1);

    print_all_clients();

    return 0;
}