//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void happy_message(const char *msg) {
    printf("\n😊😊😊 Happy Server Says: %s 😊😊😊\n", msg);
}

void clear_buffer(char *buffer) {
    memset(buffer, 0, BUFFER_SIZE);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};

    // Create the socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }
    happy_message("Socket created successfully!");

    // Binding the socket
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options failed");
        exit(EXIT_FAILURE);
    }
    happy_message("Socket options set!");

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }
    happy_message("Socket bound successfully!");

    // Start listening
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }
    happy_message("Server is listening...");

    while (1) {
        // Accept a new connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }
        happy_message("New connection established!");

        // Clear the buffer
        clear_buffer(buffer);

        // Reading the message from client
        read(new_socket, buffer, BUFFER_SIZE);
        printf("Client says: %s\n", buffer);

        // Responding to the client
        const char *greeting = "🌟 Hello from the Happy Server! 🌟";
        send(new_socket, greeting, strlen(greeting), 0);
        happy_message("Greeting message sent to client!");

        // Close the socket for this client
        close(new_socket);
        happy_message("Closed connection with the client!");
    }

    // Closing the server socket
    close(server_fd);
    happy_message("Server shutting down! Bye! 😊");
    
    return 0;
}