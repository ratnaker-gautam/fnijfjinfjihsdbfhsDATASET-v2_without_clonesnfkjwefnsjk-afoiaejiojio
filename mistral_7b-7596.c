//MISTRAL-7B DATASET v1.0 Category: Networking ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

#define SERVER_PORT 8080
#define BUFFER_SIZE 1024
#define SERVER_IP "127.0.0.1"

int main() {
    int sockfd, connfd;
    struct sockaddr_in serv_addr;
    char buffer[BUFFER_SIZE];

    // Socket creation
    printf("\nCreating socket...\n");
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket creation error");
        exit(EXIT_FAILURE);
    }

    // Setting up the server address
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &serv_addr.sin_addr);

    // Connecting to the server
    printf("\nConnecting to %s:%d...\n", SERVER_IP, SERVER_PORT);
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connection failed");
        exit(EXIT_FAILURE);
    }

    // Sending a message to the server
    printf("\nSending message to the server...\n");
    const char *message = "Hello, Server!";
    if (send(sockfd, message, strlen(message), 0) < 0) {
        perror("Error sending message to the server");
        exit(EXIT_FAILURE);
    }

    // Receiving a message from the server
    printf("\nReceiving message from the server...\n");
    ssize_t n = recv(sockfd, buffer, BUFFER_SIZE, 0);
    if (n < 0) {
        perror("Error receiving message from the server");
        exit(EXIT_FAILURE);
    }

    // Printing the message to the console
    printf("\nMessage from server: %s\n", buffer);

    // Closing the socket
    printf("\nClosing socket...\n");
    close(sockfd);

    return EXIT_SUCCESS;
}