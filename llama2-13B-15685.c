//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

struct user {
    char name[50];
    char message[100];
};

int main(void) {
    int server_fd, client_fd;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[2048];

    // Create the server socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the server socket to the address and port
    if (bind(server_fd, (struct sockaddr*) &server, sizeof(server)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        if ((client_fd = accept(server_fd, (struct sockaddr*) &client, &client_len)) < 0) {
            perror("Accept failed");
            continue;
        }

        // Read the client's message
        read(client_fd, buffer, 2048);

        // Print the client's message
        printf("Client message: %s\n", buffer);

        // Send a greeting message back to the client
        char* greeting = "Welcome to the chat server!";
        send(client_fd, greeting, strlen(greeting), 0);

        // Read the client's input again
        read(client_fd, buffer, 2048);

        // Print the client's input
        printf("Client input: %s\n", buffer);

        // Send a response back to the client
        char* response = "You said: ";
        send(client_fd, response, strlen(response), 0);

        // Close the client socket
        close(client_fd);
    }

    // Close the server socket
    close(server_fd);

    return 0;
}