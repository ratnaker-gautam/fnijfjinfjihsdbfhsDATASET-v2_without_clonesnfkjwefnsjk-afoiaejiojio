//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/wait.h>
#include <unistd.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int server_fd, client_fd;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(struct sockaddr_in);
    char buffer[256];

    // Create the server socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(1);
    }

    // Set address and port number for the server
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the server socket to the address and port
    if (bind(server_fd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        if ((client_fd = accept(server_fd, (struct sockaddr *)&client, &client_len)) < 0) {
            perror("accept failed");
            exit(1);
        }

        // Read data from the client
        read(client_fd, buffer, 256);
        printf("Client message: %s\n", buffer);

        // Send a response back to the client
        char *message = "Hello, client!";
        send(client_fd, message, strlen(message), 0);

        // Close the client socket
        close(client_fd);
    }

    return 0;
}

int main2(int argc, char *argv[]) {
    int client_fd;
    struct sockaddr_in server;
    socklen_t server_len = sizeof(struct sockaddr_in);
    char buffer[256];

    // Create the client socket
    if ((client_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(1);
    }

    // Set address and port number for the server
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr("127.0.0.1");
    server.sin_port = htons(PORT);

    // Connect to the server
    if (connect(client_fd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("connect failed");
        exit(1);
    }

    // Send a message to the server
    char *message = "Hello, server!";
    send(client_fd, message, strlen(message), 0);

    // Read data from the server
    read(client_fd, buffer, 256);
    printf("Server message: %s\n", buffer);

    // Close the client socket
    close(client_fd);

    return 0;
}