//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: Dennis Ritchie
/*
 * C Socket Programming Example
 *
 * This program demonstrates a simple client-server socket connection
 * in C programming language.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

int main(int argc, char **argv) {
    int sockfd, new_fd;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;
    char buffer[256];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    // Initialize address/port for server
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(3000);

    // Bind socket to address/port
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    // Listen for incoming connections
    listen(sockfd, 5);

    // Accept incoming connection
    clilen = sizeof(cli_addr);
    new_fd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
    if (new_fd < 0) {
        perror("ERROR on accept");
        exit(1);
    }

    // Read message from client
    bzero(buffer, 256);
    read(new_fd, buffer, 255);
    printf("Message from client: %s\n", buffer);

    // Send message to client
    bzero(buffer, 256);
    strcpy(buffer, "Hello, client!");
    write(new_fd, buffer, strlen(buffer));

    // Close socket
    close(new_fd);
    close(sockfd);

    return 0;
}