//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sock, cli_sock;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t cli_len = sizeof(cli_addr);
    char buffer[256];

    // Create server socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set address and port number
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

    // Bind server socket
    if (bind(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept incoming connection
        if ((cli_sock = accept(sock, (struct sockaddr *)&cli_addr, &cli_len)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        // Greet client
        printf("Client connected! Welcome, %s.\n", inet_ntoa(cli_addr.sin_addr));

        // Read client message
        read(cli_sock, buffer, 255);

        // Process client message
        if (strcmp(buffer, "Hello, Server!") == 0) {
            printf("Hello, %s! You are connected to me.\n", inet_ntoa(cli_addr.sin_addr));
        } else {
            printf("Invalid message. Please try again.\n");
        }

        // Send response to client
        send(cli_sock, "Hello, client! You are connected to me too.\n", 255, 0);

        // Close connection
        close(cli_sock);
    }

    close(sock);

    return 0;
}