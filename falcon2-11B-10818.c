//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

int main() {
    // Create a new socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    // Set up the socket address structure
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    servaddr.sin_port = htons(8080);

    // Connect to the web server
    if (connect(sockfd, (struct sockaddr*)&servaddr, sizeof(servaddr)) < 0) {
        perror("Error connecting");
        exit(EXIT_FAILURE);
    }

    // Create a new socket for each client
    while (1) {
        int client_sockfd = accept(sockfd, NULL, NULL);
        if (client_sockfd < 0) {
            perror("Error accepting client");
            exit(EXIT_FAILURE);
        }

        // Receive HTTP request from client
        char buf[1024];
        if (recv(client_sockfd, buf, sizeof(buf), 0) < 0) {
            perror("Error receiving request");
            close(client_sockfd);
            continue;
        }

        // Send HTTP request to web server
        if (send(sockfd, buf, strlen(buf), 0) < 0) {
            perror("Error sending request");
            close(client_sockfd);
            continue;
        }

        // Receive HTTP response from web server
        char response_buf[1024];
        int response_len = recv(sockfd, response_buf, sizeof(response_buf), 0);
        if (response_len < 0) {
            perror("Error receiving response");
            close(client_sockfd);
            continue;
        }

        // Send HTTP response to client
        if (send(client_sockfd, response_buf, response_len, 0) < 0) {
            perror("Error sending response");
            close(client_sockfd);
            continue;
        }

        // Close the client socket
        close(client_sockfd);
    }

    // Close the server socket
    close(sockfd);
    return 0;
}