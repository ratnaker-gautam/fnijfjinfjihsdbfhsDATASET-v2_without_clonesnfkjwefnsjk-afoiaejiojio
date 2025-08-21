//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: distributed
// Distributed Socket Programming Example

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define MAX_MSG_LEN 1024
#define MAX_CLIENTS 5

// Function to handle client connections
void handle_client(int client_sock) {
    char buf[MAX_MSG_LEN];
    int bytes_read;

    // Read message from client
    bytes_read = read(client_sock, buf, MAX_MSG_LEN);
    if (bytes_read < 0) {
        perror("read");
        exit(1);
    }

    // Print message from client
    printf("Received message from client: %s\n", buf);

    // Send response to client
    char response[] = "Hello, client!";
    if (write(client_sock, response, strlen(response)) < 0) {
        perror("write");
        exit(1);
    }

    // Close client socket
    close(client_sock);
}

int main(int argc, char *argv[]) {
    int server_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);

    // Create server socket
    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        perror("socket");
        exit(1);
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(12345);

    // Bind server socket
    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_sock, MAX_CLIENTS) < 0) {
        perror("listen");
        exit(1);
    }

    printf("Server listening on port %d\n", 12345);

    // Accept incoming connections
    while (1) {
        client_sock = accept(server_sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            perror("accept");
            exit(1);
        }

        // Handle client connection
        handle_client(client_sock);
    }

    return 0;
}