//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: random
/*
 * A simple C program that demonstrates socket programming in a random style.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sock, conn, n;
    char buffer[256];
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t cli_len = sizeof(cli_addr);

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket");
        exit(1);
    }

    // Set up the server address
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error binding socket");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        printf("Error listening on socket");
        exit(1);
    }

    printf("Server listening on port %d\n", PORT);

    while (1) {
        // Accept incoming connections
        conn = accept(sock, (struct sockaddr *)&cli_addr, &cli_len);
        if (conn < 0) {
            printf("Error accepting connection");
            exit(1);
        }

        // Receive data from the client
        n = recv(conn, buffer, sizeof(buffer), 0);
        if (n < 0) {
            printf("Error receiving data");
            exit(1);
        }

        // Echo the data back to the client
        send(conn, buffer, n, 0);

        // Close the connection
        close(conn);
    }

    return 0;
}