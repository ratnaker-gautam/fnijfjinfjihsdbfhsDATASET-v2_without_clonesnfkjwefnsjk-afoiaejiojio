//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void respond_to_client(int new_socket) {
    char buffer[BUFFER_SIZE];
    int valread;
    char *greetings[] = {
        "Hello, wanderer! How can I assist you today?",
        "The forest whispers secrets. What would you like to know?",
        "Ah, a curious soul! What brings you to my humble clearing?",
        "The trees are listening! Speak your heart."
    };
    int message_count = sizeof(greetings) / sizeof(greetings[0]);

    while ((valread = read(new_socket, buffer, BUFFER_SIZE)) > 0) {
        buffer[valread] = '\0';
        printf("Wanderer says: %s\n", buffer);

        if (strstr(buffer, "exit") != NULL) {
            printf("Ending the conversation as the wanderer wishes to leave...\n");
            break;
        }

        int response_index = rand() % message_count; // Get a random greeting
        send(new_socket, greetings[response_index], strlen(greetings[response_index]), 0);
    }
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Create file descriptor for socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Attach socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET; // IPv4
    address.sin_addr.s_addr = INADDR_ANY; // Accept any incoming address
    address.sin_port = htons(PORT); // Convert to big-endian for the port

    // Bind the socket to the specified IP and port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("The Forest ChatBot is waiting for wanderers...\n");

    // Accepting incoming connections
    while ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) >= 0) {
        printf("A new wanderer has entered the forest...\n");

        // Responding to the client's messages
        respond_to_client(new_socket);
        close(new_socket);
        printf("The wanderer leaves the forest...\n");
    }

    if (new_socket < 0) {
        perror("Accept failed");
        exit(EXIT_FAILURE);
    }

    close(server_fd);
    return 0;
}