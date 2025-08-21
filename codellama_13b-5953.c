//Code Llama-13B DATASET v1.0 Category: Networking ; Style: innovative
// C Networking Example Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

int main() {
    int sock, conn;
    struct sockaddr_in server, client;
    char buffer[256];
    socklen_t client_len = sizeof(client);

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket()");
        exit(1);
    }

    // Initialize server address
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(8080);

    // Bind socket to address
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind()");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen()");
        exit(1);
    }

    printf("Waiting for incoming connections...\n");

    // Accept incoming connections
    conn = accept(sock, (struct sockaddr *)&client, &client_len);
    if (conn < 0) {
        perror("accept()");
        exit(1);
    }

    // Receive data from client
    recv(conn, buffer, sizeof(buffer), 0);
    printf("Received: %s\n", buffer);

    // Send data to client
    send(conn, "Hello, client!", 13, 0);

    // Close connection
    close(conn);

    return 0;
}