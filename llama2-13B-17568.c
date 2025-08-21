//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[256];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set address and port number
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("connection failed");
        exit(EXIT_FAILURE);
    }

    // Send a message to the server
    strcpy(buffer, "Hello, server!");
    send(sock, buffer, strlen(buffer), 0);

    // Receive a message from the server
    recv(sock, buffer, 256, 0);
    printf("Received message: %s\n", buffer);

    // Send a message to the server with a custom header
    struct {
        int type;
        int data_len;
    } header = {0};
    header.type = 1; // custom header type
    header.data_len = strlen(buffer);
    send(sock, &header, sizeof(header), 0);
    send(sock, buffer, strlen(buffer), 0);

    // Receive a message from the server with a custom header
    recv(sock, buffer, 256, 0);
    printf("Received message with custom header: %s\n", buffer);

    // Close the socket
    close(sock);

    return 0;
}