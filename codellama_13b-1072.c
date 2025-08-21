//Code Llama-13B DATASET v1.0 Category: Client Server Application ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define MAX_MSG_LEN 100

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char client_msg[MAX_MSG_LEN], server_msg[MAX_MSG_LEN];

    // Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set address and port
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    listen(server_fd, MAX_CLIENTS);

    // Accept incoming connections
    client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
    if (client_fd < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    // Receive message from client
    recv(client_fd, client_msg, MAX_MSG_LEN, 0);

    // Process message
    if (strcmp(client_msg, "ROMEO") == 0) {
        strcpy(server_msg, "JULIET");
    } else if (strcmp(client_msg, "JULIET") == 0) {
        strcpy(server_msg, "ROMEO");
    } else {
        strcpy(server_msg, "UNKNOWN");
    }

    // Send response to client
    send(client_fd, server_msg, strlen(server_msg), 0);

    // Close connection
    close(client_fd);

    // Close socket
    close(server_fd);

    return 0;
}