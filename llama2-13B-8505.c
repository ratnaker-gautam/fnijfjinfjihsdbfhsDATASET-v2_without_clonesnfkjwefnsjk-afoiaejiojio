//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LEN 1024
#define MAX_SERVER_LEN 1024

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[256];

    // Initialize server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8888);

    // Bind server address to socket
    bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Listen for incoming connections
    listen(sock, 5);

    printf("Server listening on port %d...\n", server_addr.sin_port);

    while (1) {
        // Accept incoming connection
        client_len = sizeof(client_addr);
        accept(sock, (struct sockaddr *)&client_addr, &client_len);

        // Read data from client
        read(sock, buffer, 255);

        // Print received message
        printf("Received message from client: %s\n", buffer);

        // Send response to client
        char *message = "Hello, client!";
        send(sock, message, strlen(message), 0);

        // Close connection
        close(sock);
    }

    return 0;
}