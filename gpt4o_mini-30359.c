//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define CONNECTION_LIMIT 5

void puzzle_response(int client_socket) {
    char buffer[BUFFER_SIZE];
    const char *message = "Welcome to the Puzzler! Solve the riddle to win a prize:\nWhat has keys but can't open locks?\n";
    
    send(client_socket, message, strlen(message), 0);
    ssize_t bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
    buffer[bytes_received] = '\0'; // Null terminate the response

    if (strcmp(buffer, "Piano") == 0) {
        const char *correct_ans = "Correct! You're one clever cookie!\n";
        send(client_socket, correct_ans, strlen(correct_ans), 0);
    } else {
        const char *wrong_ans = "Wrong answer! Better luck next time.\n";
        send(client_socket, wrong_ans, strlen(wrong_ans), 0);
    }

    close(client_socket);
}

void start_server() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create the socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, CONNECTION_LIMIT) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Puzzler server is running on port %d... Waiting for connections...\n", PORT);

    while (1) {
        // Accept a new connection
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len)) < 0) {
            perror("Accept failed");
            continue; // Move to the next iteration
        }
        printf("New connection accepted.\n");

        // Handle puzzle response
        puzzle_response(client_socket);
    }

    // Cleanup
    close(server_socket);
}

int main() {
    start_server();
    return 0;
}