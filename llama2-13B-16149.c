//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

int main() {
    int sock, conn_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[BUFFER_SIZE];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set address and port number for the server
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(8888);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        exit(1);
    }

    printf("Server listening on port %d...\n", server_addr.sin_port);

    // Accept an incoming connection
    conn_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
    if (conn_sock < 0) {
        perror("Accept failed");
        exit(1);
    }

    printf("Connection accepted from client IP address %s and port %d\n",
           inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    // Send and receive data using the connected socket
    send(conn_sock, "Hello, client!", 13, 0);
    recv(conn_sock, buffer, BUFFER_SIZE, 0);
    printf("Received message from client: %s\n", buffer);

    // Close the connected socket
    close(conn_sock);

    // Close the listening socket
    close(sock);

    return 0;
}