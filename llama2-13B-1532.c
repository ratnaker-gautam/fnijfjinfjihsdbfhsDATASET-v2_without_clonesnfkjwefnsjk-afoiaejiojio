//LLAMA2-13B DATASET v1.0 Category: Data mining ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STRING_LENGTH 100
#define MAX_CLIENTS 10

typedef struct {
    char name[MAX_STRING_LENGTH];
    int age;
} client_t;

typedef struct {
    char name[MAX_STRING_LENGTH];
    int age;
    int total_spent;
} transaction_t;

// Global variables
client_t clients[MAX_CLIENTS];
transaction_t transactions[MAX_CLIENTS];

int main() {
    // Initialize clients and transactions arrays
    for (int i = 0; i < MAX_CLIENTS; i++) {
        clients[i].name[0] = '\0';
        clients[i].age = 0;
    }
    for (int i = 0; i < MAX_CLIENTS; i++) {
        transactions[i].name[0] = '\0';
        transactions[i].age = 0;
        transactions[i].total_spent = 0;
    }

    // Generate some random data
    for (int i = 0; i < 10; i++) {
        // Generate a random client name
        sprintf(clients[i].name, "Client %d", i);
        clients[i].age = rand() % 100;

        // Generate a random transaction amount
        int transaction_amount = rand() % 100;
        transactions[i].total_spent = transaction_amount;
        sprintf(transactions[i].name, "Transaction %d", i);
    }

    // Print the happy data mining results!
    for (int i = 0; i < MAX_CLIENTS; i++) {
        printf("Client %d: %s, age %d, spent %d\n", i, clients[i].name, clients[i].age, transactions[i].total_spent);
    }

    return 0;
}