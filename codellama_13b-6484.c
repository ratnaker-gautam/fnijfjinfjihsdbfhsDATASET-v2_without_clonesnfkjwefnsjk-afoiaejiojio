//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: synchronous
// TCP/IP Programming Example - Synchronous Style
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, new_sockfd, valread;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;
    char buffer[BUF_SIZE];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(1);
    }

    // Initialize address/port
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind socket
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    listen(sockfd, 3);
    clilen = sizeof(cli_addr);

    // Accept incoming connections
    new_sockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
    if (new_sockfd < 0) {
        perror("accept failed");
        exit(1);
    }

    // Read data from client
    valread = read(new_sockfd, buffer, BUF_SIZE);
    if (valread < 0) {
        perror("read failed");
        exit(1);
    }

    // Send data to client
    if (send(new_sockfd, buffer, valread, 0) < 0) {
        perror("send failed");
        exit(1);
    }

    // Close sockets
    close(new_sockfd);
    close(sockfd);

    return 0;
}