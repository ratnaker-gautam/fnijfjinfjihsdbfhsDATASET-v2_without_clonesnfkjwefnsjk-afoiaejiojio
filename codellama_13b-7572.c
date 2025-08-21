//Code Llama-13B DATASET v1.0 Category: Networking ; Style: optimized
/*
 * Optimized Networking Example Program
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define BUFSIZE 1024
#define PORT 8080

int main(int argc, char *argv[]) {
    int sock, client_sock;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buf[BUFSIZE];

    // Create the socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Set the server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = htonl(INADDR_ANY);
    server.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Error listening on socket");
        exit(1);
    }

    // Accept incoming connections
    client_sock = accept(sock, (struct sockaddr *)&client, &client_len);
    if (client_sock < 0) {
        perror("Error accepting connection");
        exit(1);
    }

    // Receive data from the client
    while (1) {
        int n = recv(client_sock, buf, BUFSIZE, 0);
        if (n < 0) {
            perror("Error receiving data");
            exit(1);
        }
        if (n == 0) {
            break;
        }
        printf("Received %d bytes: %s\n", n, buf);
    }

    // Send data to the client
    char *message = "Hello, client!";
    int n = send(client_sock, message, strlen(message), 0);
    if (n < 0) {
        perror("Error sending data");
        exit(1);
    }

    // Close the socket
    close(client_sock);
    close(sock);

    return 0;
}