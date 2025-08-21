//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    int bytes_sent;

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connect failed");
        exit(EXIT_FAILURE);
    }

    // Print the pattern on the server
    for (int i = 0; i < 10; i++) {
        sprintf(buffer, "Hello, client! You are node %d. ", i);
        bytes_sent = send(sock, buffer, strlen(buffer), 0);
        if (bytes_sent < 0) {
            perror("Send failed");
            exit(EXIT_FAILURE);
        }
    }

    // Print the pattern on the client
    for (int i = 0; i < 10; i++) {
        sprintf(buffer, "Node %d says: Hello, client! You are node %d. ", i, i);
        bytes_sent = send(sock, buffer, strlen(buffer), 0);
        if (bytes_sent < 0) {
            perror("Send failed");
            exit(EXIT_FAILURE);
        }
    }

    // Close the socket
    close(sock);

    return 0;
}