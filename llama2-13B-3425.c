//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <arpa/inet.h>

#define PORT 80
#define IP_ADDR "192.168.1.100"

int main(int argc, char *argv[]) {
    int sock, cli_sock;
    struct sockaddr_in server, cli_server;
    socklen_t client_len = sizeof(cli_server);
    char buffer[256];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set address and port number
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr(IP_ADDR);
    server.sin_port = htons(PORT);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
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
        // Accept an incoming connection
        cli_sock = accept(sock, (struct sockaddr *)&cli_server, &client_len);
        if (cli_sock < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        // Read data from the client
        read(cli_sock, buffer, 256);

        // Check if the client is the allowed IP address
        if (inet_addr(IP_ADDR) != inet_addr(cli_server.sin_addr.s_addr)) {
            printf("Client IP address not allowed\n");
            close(cli_sock);
            continue;
        }

        // If the client is allowed, print a message and send a response
        printf("Client IP address: %s\n", cli_server.sin_addr.s_addr);
        send(cli_sock, "Hello, client!", 13, 0);

        // Close the socket
        close(cli_sock);
    }

    // Close the server socket
    close(sock);

    return 0;
}