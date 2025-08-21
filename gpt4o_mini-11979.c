//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CLIENTS 1000
#define MAX_BUFF_SIZE 256

typedef struct {
    int id;
    char name[MAX_BUFF_SIZE];
    float balance;
} Client;

Client clients[MAX_CLIENTS];
int client_count = 0;

// Function to add client
void add_client(int id, const char *name, float balance) {
    if (client_count >= MAX_CLIENTS) {
        fprintf(stderr, "Error: Max clients limit reached.\n");
        return;
    }
    clients[client_count].id = id;
    strncpy(clients[client_count].name, name, MAX_BUFF_SIZE);
    clients[client_count].balance = balance;
    client_count++;
}

// Function to remove client by ID
void remove_client(int id) {
    for (int i = 0; i < client_count; i++) {
        if (clients[i].id == id) {
            for (int j = i; j < client_count - 1; j++) {
                clients[j] = clients[j + 1];
            }
            client_count--;
            return;
        }
    }
    fprintf(stderr, "Error: Client with ID %d not found.\n", id);
}

// Function to find a client by ID
Client* find_client(int id) {
    for (int i = 0; i < client_count; i++) {
        if (clients[i].id == id) {
            return &clients[i];
        }
    }
    return NULL;
}

// Function to simulate transactions
void process_transactions() {
    printf("Processing transactions...\n");
    for (int i = 0; i < client_count; i++) {
        float transaction_amount = ((rand() % 100) - 50) / 10.0; // Random amount between -5 and 5
        clients[i].balance += transaction_amount;
        printf("Client ID: %d, New Balance: %.2f\n", clients[i].id, clients[i].balance);
    }
}

// Function to print all clients
void print_clients() {
    printf("\nList of Clients:\n");
    for (int i = 0; i < client_count; i++) {
        printf("ID: %d, Name: %s, Balance: %.2f\n", clients[i].id, clients[i].name, clients[i].balance);
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    // Adding clients
    add_client(1, "Alice", 100.50);
    add_client(2, "Bob", 200.75);
    add_client(3, "Charlie", 150.20);
    add_client(4, "Diana", 300.00);
    add_client(5, "Ethan", 250.00);

    // Print initial state
    print_clients();

    // Process transactions
    process_transactions();

    // Print updated state
    print_clients();

    // Find a client by ID
    Client *client = find_client(3);
    if (client) {
        printf("\nFound Client: ID: %d, Name: %s, Balance: %.2f\n", client->id, client->name, client->balance);
    } else {
        printf("\nClient with ID 3 not found.\n");
    }

    // Remove a client
    remove_client(2);
    printf("\nAfter removing Client ID 2:\n");
    print_clients();

    // Attempt to remove a non-existing client
    remove_client(6);

    return 0;
}