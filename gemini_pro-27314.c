//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: distributed
// Distributed Expense Tracker

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Constants
#define PORT 8080
#define MAX_CLIENTS 10
#define MAX_TRANSACTIONS 100

// Data structures
typedef struct {
    int id;
    char name[255];
    double balance;
} User;

typedef struct {
    int id;
    int user_id;
    char description[255];
    double amount;
} Transaction;

// Global variables
User users[MAX_CLIENTS];
Transaction transactions[MAX_TRANSACTIONS];
int num_users = 0;
int num_transactions = 0;

// Function prototypes
void add_user(char *name);
void add_transaction(int user_id, char *description, double amount);
void print_users();
void print_transactions();

// Main function
int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Bind the socket to the port
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for connections
    if (listen(sockfd, MAX_CLIENTS) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Accept connections and handle requests
    while (1) {
        // Accept a connection
        int connfd = accept(sockfd, (struct sockaddr *)NULL, NULL);
        if (connfd == -1) {
            perror("accept");
            continue;
        }

        // Read the request from the client
        char request[255];
        if (read(connfd, request, sizeof(request)) == -1) {
            perror("read");
            close(connfd);
            continue;
        }

        // Parse the request
        char *tokens[3];
        char *token = strtok(request, " ");
        int i = 0;
        while (token != NULL) {
            tokens[i++] = token;
            token = strtok(NULL, " ");
        }

        // Handle the request
        if (strcmp(tokens[0], "ADD_USER") == 0) {
            add_user(tokens[1]);
        } else if (strcmp(tokens[0], "ADD_TRANSACTION") == 0) {
            add_transaction(atoi(tokens[1]), tokens[2], atof(tokens[3]));
        } else if (strcmp(tokens[0], "PRINT_USERS") == 0) {
            print_users(connfd);
        } else if (strcmp(tokens[0], "PRINT_TRANSACTIONS") == 0) {
            print_transactions(connfd);
        } else {
            // Invalid request
            char *response = "Invalid request";
            if (write(connfd, response, strlen(response)) == -1) {
                perror("write");
            }
        }

        // Close the connection
        close(connfd);
    }

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}

// Add a user
void add_user(char *name) {
    users[num_users].id = num_users + 1;
    strcpy(users[num_users].name, name);
    users[num_users].balance = 0.0;
    num_users++;
}

// Add a transaction
void add_transaction(int user_id, char *description, double amount) {
    transactions[num_transactions].id = num_transactions + 1;
    transactions[num_transactions].user_id = user_id;
    strcpy(transactions[num_transactions].description, description);
    transactions[num_transactions].amount = amount;
    num_transactions++;

    // Update the user's balance
    users[user_id - 1].balance += amount;
}

// Print the users
void print_users() {
    for (int i = 0; i < num_users; i++) {
        printf("User %d: %s (%.2f)\n", users[i].id, users[i].name, users[i].balance);
    }
}

// Print the transactions
void print_transactions() {
    for (int i = 0; i < num_transactions; i++) {
        printf("Transaction %d: %s (%.2f)\n", transactions[i].id, transactions[i].description, transactions[i].amount);
    }
}