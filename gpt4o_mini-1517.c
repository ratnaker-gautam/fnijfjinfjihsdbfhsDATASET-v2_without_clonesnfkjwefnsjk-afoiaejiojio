//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>

#define PORT 8080
#define MAX_CONNECTIONS 10
#define BUFFER_SIZE 1024

void detective_work(const int client_sock) {
    char buffer[BUFFER_SIZE];
    int read_size;

    // Initial greeting to the client
    const char *greeting = "Greetings, dear client! You have reached the finest firewall - a riddle wrapped in a mystery.";
    send(client_sock, greeting, strlen(greeting), 0);

    // Keep communication going with the client
    while ((read_size = recv(client_sock, buffer, sizeof(buffer), 0)) > 0) {
        buffer[read_size] = '\0'; // Null-terminate the received data
        printf("Client: %s\n", buffer);

        // A simple verification to detect troubles
        if (strstr(buffer, "intruder") != NULL) {
            const char *warning = "Stop! An intruder has been detected! Exiting the conversation.";
            send(client_sock, warning, strlen(warning), 0);
            break; // Exit on suspicious words
        } else {
            // Echo back to the detective
            char *response = malloc(BUFFER_SIZE);
            snprintf(response, BUFFER_SIZE, "I see, you say: %s. What else do you have for me?", buffer);
            send(client_sock, response, strlen(response), 0);
            free(response);
        }
    }

    // Closing the connection
    printf("Closing connection with the client...\n");
    close(client_sock);
}

int main() {
    int server_fd, client_sock;
    struct sockaddr_in address;
    int option = 1;
    int addrlen = sizeof(address);

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set socket options
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &option, sizeof(option))) {
        perror("Setsockopt failed");
        exit(EXIT_FAILURE);
    }

    // Setting up the address structure
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_fd, MAX_CONNECTIONS) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Sherlock's Firewall is now listening on port %d...\n", PORT);

    while (1) {
        // Accept a new client connection
        if ((client_sock = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            continue;
        }

        printf("A new client has connected!\n");
        detective_work(client_sock);
    }

    // Close server socket
    close(server_fd);
    return 0;
}