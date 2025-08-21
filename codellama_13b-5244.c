//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[256];
    char message[256];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        printf("Error creating socket\n");
        return -1;
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Connect to the server
    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error connecting to server\n");
        return -1;
    }

    // Send a message to the server
    strcpy(message, "Hello, server!\n");
    if (send(sock, message, strlen(message), 0) < 0) {
        printf("Error sending message to server\n");
        return -1;
    }

    // Receive a message from the server
    if (recv(sock, buffer, 256, 0) < 0) {
        printf("Error receiving message from server\n");
        return -1;
    }
    printf("Received message: %s\n", buffer);

    // Close the socket
    close(sock);

    return 0;
}