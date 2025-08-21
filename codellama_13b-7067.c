//Code Llama-13B DATASET v1.0 Category: Client Server Application ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sock, client_sock;
    struct sockaddr_in server, client;
    socklen_t client_len;
    char buffer[256];
    int n;

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    // Initialize server address
    bzero((char *) &server, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind socket to address
    if (bind(sock, (struct sockaddr *) &server, sizeof(server)) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen");
        exit(1);
    }

    printf("Server listening on port %d\n", PORT);

    // Accept incoming connections
    while (1) {
        client_len = sizeof(client);
        client_sock = accept(sock, (struct sockaddr *) &client, &client_len);
        if (client_sock < 0) {
            perror("accept");
            exit(1);
        }

        // Handle incoming connections
        while (1) {
            bzero(buffer, 256);
            n = read(client_sock, buffer, 255);
            if (n < 0) {
                perror("read");
                exit(1);
            }

            if (n == 0) {
                break;
            }

            printf("Received: %s\n", buffer);

            n = write(client_sock, buffer, n);
            if (n < 0) {
                perror("write");
                exit(1);
            }
        }

        close(client_sock);
    }

    return 0;
}