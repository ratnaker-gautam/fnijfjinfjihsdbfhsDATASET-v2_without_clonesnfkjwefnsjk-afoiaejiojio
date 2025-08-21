//Code Llama-13B DATASET v1.0 Category: Chat server ; Style: relaxed
// chat_server.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_CONNECTIONS 5
#define BUFFER_SIZE 1024

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[BUFFER_SIZE];
    int i;

    // Create the server socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == 0) {
        perror("socket failed");
        exit(1);
    }

    // Set the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the address
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_fd, MAX_CONNECTIONS) < 0) {
        perror("listen failed");
        exit(1);
    }

    while (1) {
        printf("Waiting for incoming connections...\n");

        // Accept an incoming connection
        client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
        if (client_fd < 0) {
            perror("accept failed");
            exit(1);
        }

        printf("Connection accepted\n");

        // Receive message from the client
        if (recv(client_fd, buffer, BUFFER_SIZE, 0) < 0) {
            perror("recv failed");
            exit(1);
        }

        printf("Message received: %s\n", buffer);

        // Send message back to the client
        if (send(client_fd, buffer, strlen(buffer), 0) < 0) {
            perror("send failed");
            exit(1);
        }

        printf("Message sent\n");

        // Close the client socket
        close(client_fd);
        printf("Connection closed\n");
    }

    // Close the server socket
    close(server_fd);

    return 0;
}