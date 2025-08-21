//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 256

void respond_to_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    const char *response = "Riddle me this: What has keys but can't open locks?";

    // Send a response to the client
    send(client_socket, response, strlen(response), 0);
    printf("Sent to client: %s\n", response);

    // Wait for client's answer
    recv(client_socket, buffer, BUFFER_SIZE, 0);
    printf("Client's response: %s\n", buffer);

    // A simple check on the answer
    if (strcmp(buffer, "Piano") == 0) {
        const char *correct_response = "Correct! You're smarter than the average bear!";
        send(client_socket, correct_response, strlen(correct_response), 0);
    } else {
        const char *wrong_response = "Nope! Try again! Better luck next time!";
        send(client_socket, wrong_response, strlen(wrong_response), 0);
    }

    close(client_socket);
}

int main() {
    int server_fd, client_socket;
    struct sockaddr_in address;
    int opt = 1, addr_len = sizeof(address);

    // Create socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Attach socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("Set socket options failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY; // Bind to localhost
    address.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d...\n", PORT);

    while (1) {
        // Accept a connection
        if ((client_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addr_len)) < 0) {
            perror("Accepting client connection failed");
            exit(EXIT_FAILURE);
        }
        respond_to_client(client_socket);
    }

    return 0;
}