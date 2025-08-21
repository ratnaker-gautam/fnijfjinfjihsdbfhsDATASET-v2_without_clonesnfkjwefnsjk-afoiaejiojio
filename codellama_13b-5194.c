//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: systematic
// A simple TCP echo server program in C
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    int sock, client_sock, bytes_read, client_len;
    char buffer[256];
    struct sockaddr_in server_addr, client_addr;

    // Create a TCP socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(1);
    }

    // Set the server address and port
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind the socket to the server address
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
    client_len = sizeof(client_addr);
    if ((client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len)) < 0) {
        perror("accept");
        exit(1);
    }

    // Receive the message from the client
    bytes_read = recv(client_sock, buffer, 255, 0);
    if (bytes_read < 0) {
        perror("recv");
        exit(1);
    }

    // Print the message to the console
    printf("Received message: %s\n", buffer);

    // Send the message back to the client
    bytes_read = send(client_sock, buffer, bytes_read, 0);
    if (bytes_read < 0) {
        perror("send");
        exit(1);
    }

    // Close the socket
    close(client_sock);

    return 0;
}