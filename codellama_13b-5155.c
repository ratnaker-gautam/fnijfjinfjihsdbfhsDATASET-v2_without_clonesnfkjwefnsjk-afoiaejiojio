//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: unmistakable
// A unique C TCP/IP programming example program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

int main() {
    int sock;
    struct sockaddr_in server;
    struct sockaddr_in client;
    socklen_t client_len = sizeof(client);
    char buffer[BUFFER_SIZE];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        exit(1);
    }

    // Set up the server address
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr("127.0.0.1");
    server.sin_port = htons(8080);

    // Bind the socket to the server address
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen");
        exit(1);
    }

    printf("Server listening on port %d\n", 8080);

    // Accept an incoming connection
    int client_sock = accept(sock, (struct sockaddr *)&client, &client_len);
    if (client_sock < 0) {
        perror("accept");
        exit(1);
    }

    printf("Client connected: %s:%d\n", inet_ntoa(client.sin_addr), ntohs(client.sin_port));

    // Receive data from the client
    int bytes_received = recv(client_sock, buffer, BUFFER_SIZE, 0);
    if (bytes_received < 0) {
        perror("recv");
        exit(1);
    }

    printf("Received %d bytes from client\n", bytes_received);

    // Send a response to the client
    char *response = "Hello, client!";
    int bytes_sent = send(client_sock, response, strlen(response), 0);
    if (bytes_sent < 0) {
        perror("send");
        exit(1);
    }

    printf("Sent %d bytes to client\n", bytes_sent);

    // Close the socket
    close(client_sock);

    return 0;
}