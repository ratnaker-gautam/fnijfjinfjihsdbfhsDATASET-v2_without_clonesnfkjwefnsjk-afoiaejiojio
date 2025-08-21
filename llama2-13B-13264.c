//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

// Structure to represent a bank account
typedef struct {
    int balance;
} account_t;

// Function to create a new bank account
account_t* create_account(int balance) {
    account_t* account = malloc(sizeof(account_t));
    account->balance = balance;
    return account;
}

// Function to deposit money into an account
void deposit(account_t* account, int amount) {
    account->balance += amount;
}

// Function to withdraw money from an account
void withdraw(account_t* account, int amount) {
    if (amount > account->balance) {
        printf("Insufficient balance\n");
        return;
    }
    account->balance -= amount;
}

// Function to create a new server and listen for connections
void start_server(int port) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_addr.s_addr = INADDR_ANY,
        .sin_port = htons(port)
    };
    bind(sock, (struct sockaddr*)&server_addr, sizeof(server_addr));
    listen(sock, 5);
    printf("Server listening on port %d...\n", port);
}

// Function to handle incoming client connections
void handle_client(int sock) {
    int client_addr_len = sizeof(struct sockaddr_in);
    struct sockaddr_in client_addr;
    getpeername(sock, (struct sockaddr*)&client_addr, &client_addr_len);
    int client_port = ntohs(client_addr.sin_port);
    printf("Client connected from IP %s on port %d...\n",
           inet_ntoa(client_addr.sin_addr), client_port);

    // Receive request from client
    char request[1024];
    read(sock, request, 1024);
    printf("Received request: %s\n", request);

    // Parse request and perform appropriate action
    if (strcmp(request, "deposit") == 0) {
        int amount;
        if (sscanf(request, "deposit %d", &amount) == 1) {
            account_t* account = create_account(amount);
            deposit(account, amount);
            send(sock, "Account created successfully\n", 19, 0);
        } else {
            send(sock, "Invalid request\n", 11, 0);
        }
    } else if (strcmp(request, "withdraw") == 0) {
        int amount;
        if (sscanf(request, "withdraw %d", &amount) == 1) {
            account_t* account = create_account(amount);
            withdraw(account, amount);
            send(sock, "Withdrawal successful\n", 14, 0);
        } else {
            send(sock, "Invalid request\n", 11, 0);
        }
    } else {
        send(sock, "Unsupported request\n", 14, 0);
    }

    // Close connection
    close(sock);
}

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    start_server(PORT);

    while (1) {
        handle_client(sock);
    }

    return 0;
}