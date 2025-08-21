//Falcon2-11B DATASET v1.0 Category: Expense Tracker ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

// Define the maximum number of clients allowed to connect to the server
#define MAX_CLIENTS 10

// Function to handle client connections
void handle_client(int client_socket) {
    // Get the client's name and budget amount
    char name[100], budget[20];
    if (read(client_socket, name, 100) < 0) {
        perror("read");
        close(client_socket);
        return;
    }
    if (read(client_socket, budget, 20) < 0) {
        perror("read");
        close(client_socket);
        return;
    }
    
    // Print the client's name and budget to the server
    printf("New client: %s, budget: %s\n", name, budget);
    
    // Send the client's budget back to the client
    if (write(client_socket, budget, 20) < 0) {
        perror("write");
        close(client_socket);
        return;
    }
    
    // Close the client's socket
    close(client_socket);
}

// Function to handle client requests
void handle_request(int client_socket, int request_type) {
    // Check the type of request and handle it accordingly
    if (request_type == 1) {
        // Add a new expense
        char expense[100];
        if (read(client_socket, expense, 100) < 0) {
            perror("read");
            close(client_socket);
            return;
        }
        printf("Expense added: %s\n", expense);
    } else if (request_type == 2) {
        // Remove an expense
        char expense[100];
        if (read(client_socket, expense, 100) < 0) {
            perror("read");
            close(client_socket);
            return;
        }
        printf("Expense removed: %s\n", expense);
    } else if (request_type == 3) {
        // Get the current balance
        char balance[20];
        if (read(client_socket, balance, 20) < 0) {
            perror("read");
            close(client_socket);
            return;
        }
        printf("Current balance: %s\n", balance);
    } else if (request_type == 4) {
        // Get the total expenses
        char expenses[100];
        if (read(client_socket, expenses, 100) < 0) {
            perror("read");
            close(client_socket);
            return;
        }
        printf("Total expenses: %s\n", expenses);
    } else {
        // Invalid request type
        printf("Invalid request type\n");
    }
    
    // Close the client's socket
    close(client_socket);
}

// Function to handle incoming connections
void handle_incoming_connections(int server_socket) {
    // Accept incoming connections and handle them
    struct sockaddr_in client_address;
    socklen_t client_address_length = sizeof(client_address);
    int client_socket = accept(server_socket, (struct sockaddr*)&client_address, &client_address_length);
    if (client_socket < 0) {
        perror("accept");
        return;
    }
    
    // Print the client's address
    printf("Client connected from: %s:%d\n", inet_ntoa(client_address.sin_addr), ntohs(client_address.sin_port));
    
    // Handle the client's requests
    char request[100];
    if (read(client_socket, request, 100) < 0) {
        perror("read");
        close(client_socket);
        return;
    }
    printf("Request: %s\n", request);
    
    int request_type = atoi(request);
    if (request_type < 1 || request_type > 4) {
        // Invalid request type
        printf("Invalid request type\n");
        close(client_socket);
        return;
    }
    
    handle_request(client_socket, request_type);
}

// Function to initialize the server
void initialize_server(int server_socket) {
    // Set up the server socket
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(8080);
    
    // Bind the server socket to the address and port
    if (bind(server_socket, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
        perror("bind");
        return;
    }
    
    // Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("listen");
        return;
    }
    
    // Handle incoming connections
    while (1) {
        handle_incoming_connections(server_socket);
    }
}

// Function to create and start the server
int start_server() {
    // Create a socket
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("socket");
        return -1;
    }
    
    // Initialize the server
    initialize_server(server_socket);
    
    // Close the socket
    close(server_socket);
    return 0;
}

int main() {
    // Start the server
    int result = start_server();
    if (result < 0) {
        printf("Server start failed\n");
        return -1;
    }
    
    // Exit the program
    return 0;
}