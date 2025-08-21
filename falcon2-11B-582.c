//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up server address struct
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    // Bind to the port
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    listen(sockfd, 5);

    while (1) {
        // Accept a connection
        sockfd = accept(sockfd, (struct sockaddr *) &cli_addr, (socklen_t *) &n);
        if (sockfd < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Receive data from client
        bzero(buffer, 1024);
        n = recv(sockfd, buffer, 1024, 0);
        if (n < 0) {
            perror("recv failed");
            exit(EXIT_FAILURE);
        }

        // Send data back to client
        send(sockfd, buffer, n, 0);

        // Close the connection
        close(sockfd);
    }

    return 0;
}