//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_CONNECTIONS 100
#define MAX_MESSAGE_LENGTH 1024

struct client_info {
    int sock;
    char ip_address[INET_ADDRSTRLEN];
    char username[50];
};

int main(int argc, char *argv[]) {
    int server_fd, client_fd;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[MAX_MESSAGE_LENGTH];
    int num_clients = 0;

    // Create the server socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set address and port number for the server
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(1234);

    // Bind the server socket to the address and port
    if (bind(server_fd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_fd, MAX_CLIENT_CONNECTIONS) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", server.sin_port);

    while (1) {
        // Accept an incoming connection
        client_fd = accept(server_fd, (struct sockaddr *)&client, &client_len);
        if (client_fd < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        // Get the IP address and username of the client
        getpeername(client_fd, (struct sockaddr *)&client, &client_len);
        inet_ntop(AF_INET, &client.sin_addr, buffer, sizeof(buffer));
        printf("New client connection from %s\n", buffer);

        // Handle the client connection
        while (1) {
            // Receive a message from the client
            recv(client_fd, buffer, MAX_MESSAGE_LENGTH, 0);

            // Print the message
            printf("Received message from %s: %s\n", buffer, buffer);

            // Send a response back to the client
            send(client_fd, "Hello, client!", 13, 0);
        }

        // Close the client connection
        close(client_fd);
    }

    return 0;
}