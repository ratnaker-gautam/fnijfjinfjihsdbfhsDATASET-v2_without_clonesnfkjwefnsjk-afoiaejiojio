//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

struct server_info {
    int sock;
    struct sockaddr_in server_addr;
};

int main(int argc, char *argv[]) {
    int sock, client_sock;
    struct server_info server;
    socklen_t client_len = sizeof(struct sockaddr_in);
    char buffer[256];

    // Create the server socket
    if ((server.sock = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set address and port number
    server.server_addr.sin_family = AF_INET;
    server.server_addr.sin_addr.s_addr = INADDR_ANY;
    server.server_addr.sin_port = htons(PORT);

    // Bind the server socket
    if (bind(server.sock, (struct sockaddr *)&server.server_addr, sizeof(server.server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server.sock, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        if ((client_sock = accept(server.sock, (struct sockaddr *)NULL, &client_len)) < 0) {
            perror("accept failed");
            continue;
        }

        // Read data from the client
        read(client_sock, buffer, 256);

        // Print the received data
        printf("Received message: %s\n", buffer);

        // Send a response back to the client
        char *message = "Hello, client!";
        send(client_sock, message, strlen(message), 0);

        // Close the client socket
        close(client_sock);
    }

    return 0;
}