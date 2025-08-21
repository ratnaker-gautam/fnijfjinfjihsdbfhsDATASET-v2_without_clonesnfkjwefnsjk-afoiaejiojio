//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server_addr;
    socklen_t client_len = sizeof(struct sockaddr_in);
    char buffer[BUFFER_SIZE];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, client_len) < 0) {
        perror("Connect failed");
        exit(1);
    }

    // Send a message to the server
    strcpy(buffer, "Hello, server!");
    send(sock, buffer, strlen(buffer), 0);

    // Receive a message from the server
    recv(sock, buffer, BUFFER_SIZE, 0);
    printf("Received message: %s\n", buffer);

    // Send another message to the server
    strcpy(buffer, "Hello again, server!");
    send(sock, buffer, strlen(buffer), 0);

    // Receive another message from the server
    recv(sock, buffer, BUFFER_SIZE, 0);
    printf("Received message: %s\n", buffer);

    // Close the socket
    close(sock);

    return 0;
}