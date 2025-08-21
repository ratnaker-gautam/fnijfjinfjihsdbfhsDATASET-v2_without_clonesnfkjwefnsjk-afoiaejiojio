//Code Llama-13B DATASET v1.0 Category: Client Server Application ; Style: thoughtful
// C Client-Server Application Example Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_BUF_LEN 1024

int main() {
    // Create socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Setup address struct
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Connect to server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    // Send message to server
    char *message = "Hello, server!";
    send(sock, message, strlen(message), 0);

    // Receive message from server
    char buffer[MAX_BUF_LEN];
    int recv_len = recv(sock, buffer, MAX_BUF_LEN, 0);
    if (recv_len < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Print received message
    printf("Received message: %s\n", buffer);

    // Close socket
    close(sock);

    return EXIT_SUCCESS;
}