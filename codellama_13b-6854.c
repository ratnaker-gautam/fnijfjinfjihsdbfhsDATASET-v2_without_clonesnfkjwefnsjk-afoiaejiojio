//Code Llama-13B DATASET v1.0 Category: Networking ; Style: puzzling
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>

int main() {
    // Create a TCP socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    // Set the port number
    int port = 8080;

    // Set the server address
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen");
        exit(1);
    }

    // Accept an incoming connection
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
    if (client_sock < 0) {
        perror("accept");
        exit(1);
    }

    // Receive a message from the client
    char buffer[1024];
    int n = recv(client_sock, buffer, sizeof(buffer), 0);
    if (n < 0) {
        perror("recv");
        exit(1);
    }

    // Print the message
    printf("Received message: %s\n", buffer);

    // Send a message to the client
    const char *message = "Hello, client!";
    n = send(client_sock, message, strlen(message), 0);
    if (n < 0) {
        perror("send");
        exit(1);
    }

    // Close the socket
    close(sock);

    return 0;
}