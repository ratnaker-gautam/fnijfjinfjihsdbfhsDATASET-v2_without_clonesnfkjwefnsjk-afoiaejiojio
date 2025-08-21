//Code Llama-13B DATASET v1.0 Category: Chat server ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/time.h>

#define MAX_CLIENTS 5
#define MAX_MSG_SIZE 1024

int main() {
    // Create a TCP socket
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("Failed to create socket");
        exit(1);
    }

    // Bind the socket to a specific port and IP address
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8000);
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Failed to bind socket");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("Failed to listen for incoming connections");
        exit(1);
    }

    // Accept incoming connections
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_addr_len);
    if (client_fd < 0) {
        perror("Failed to accept incoming connection");
        exit(1);
    }

    // Read messages from the client
    char client_msg[MAX_MSG_SIZE];
    while (1) {
        int bytes_read = recv(client_fd, client_msg, MAX_MSG_SIZE, 0);
        if (bytes_read < 0) {
            perror("Failed to read message from client");
            break;
        }
        if (bytes_read == 0) {
            break;
        }
        printf("Received message from client: %s\n", client_msg);

        // Echo the message back to the client
        if (send(client_fd, client_msg, bytes_read, 0) < 0) {
            perror("Failed to send message to client");
            break;
        }
    }

    // Close the client connection
    close(client_fd);

    return 0;
}