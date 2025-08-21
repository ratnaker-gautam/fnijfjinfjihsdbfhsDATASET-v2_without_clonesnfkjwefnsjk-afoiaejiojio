//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: scalable
/*
 * A scalable socket programming example in C
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CONNECTIONS 100
#define MAX_BUFFER_SIZE 1024

int main(int argc, char **argv) {
    int sock, client_sock;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[MAX_BUFFER_SIZE];
    int n;

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Bind socket to address
    memset((char *) &server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(8080);
    if (bind(sock, (struct sockaddr *) &server, sizeof(server)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    if (listen(sock, MAX_CONNECTIONS) < 0) {
        perror("Error listening for connections");
        exit(1);
    }

    printf("Server listening on port 8080...\n");

    while (1) {
        // Accept incoming connections
        client_sock = accept(sock, (struct sockaddr *) &client, &client_len);
        if (client_sock < 0) {
            perror("Error accepting connection");
            exit(1);
        }

        printf("New connection from %s\n", inet_ntoa(client.sin_addr));

        // Read data from client
        n = recv(client_sock, buffer, MAX_BUFFER_SIZE, 0);
        if (n < 0) {
            perror("Error reading from socket");
            exit(1);
        }

        printf("Received %d bytes from client\n", n);

        // Echo data back to client
        n = send(client_sock, buffer, n, 0);
        if (n < 0) {
            perror("Error writing to socket");
            exit(1);
        }

        printf("Echoed %d bytes back to client\n", n);

        // Close connection
        close(client_sock);
    }

    // Close socket
    close(sock);

    return 0;
}