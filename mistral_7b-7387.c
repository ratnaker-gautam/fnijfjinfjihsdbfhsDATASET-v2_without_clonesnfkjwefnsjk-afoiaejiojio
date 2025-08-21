//MISTRAL-7B DATASET v1.0 Category: Networking ; Style: modular
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void error_handler(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main() {
    int sockfd, connfd;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;
    char buffer[BUFFER_SIZE];

    // Socket creation and verification
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error_handler("ERROR opening socket");
    }
    printf("Socket created\n");

    // Prepare the sockaddr_in structure
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind the socket to the specified port
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        error_handler("ERROR on binding");
    }
    printf("Socket bind complete\n");

    // Listen for incoming connections
    listen(sockfd, 3);

    printf("Waiting for incoming connections...\n");

    // Accept an incoming connection
    clilen = sizeof(cli_addr);
    connfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (connfd < 0) {
        error_handler("ERROR on accept");
    }
    printf("Connection accepted\n");

    // Read the incoming message and send a response
    ssize_t read_size;
    while ((read_size = recv(connfd, buffer, BUFFER_SIZE, 0)) > 0) {
        printf("Received message: %s\n", buffer);
        send(connfd, "Hello from server!", strlen("Hello from server!"), 0);
    }
    if (read_size == 0) {
        printf("Client disconnected\n");
    } else if (read_size < 0) {
        error_handler("ERROR reading from socket");
    }

    // Close the connection
    close(connfd);

    // Close the listening socket
    close(sockfd);

    printf("Closed the socket\n");
    return 0;
}