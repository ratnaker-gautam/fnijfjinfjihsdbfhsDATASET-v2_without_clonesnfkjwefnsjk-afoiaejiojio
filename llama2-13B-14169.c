//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

#define MAX_CONNECTIONS 10
#define PORT 8080

int main(int argc, char *argv[]) {
    // Initialize socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set address and port number
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    // Bind socket to address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, MAX_CONNECTIONS) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening for incoming connections...\n");

    // Accept and handle incoming connections
    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    char buffer[1024];
    while (1) {
        // Read data from client
        recv(client_sock, buffer, 1024, 0);

        // Print received data
        printf("Received message: %s\n", buffer);

        // Send response to client
        send(client_sock, "Hello, client!", 13, 0);
    }

    // Close client socket
    close(client_sock);

    // Close server socket
    close(sock);

    return 0;
}