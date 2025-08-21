//Falcon2-11B DATASET v1.0 Category: Networking ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    // Create a socket
    int sockfd;
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Create a server socket
    struct sockaddr_in server;
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;
    int yes = 1;
    if (bind(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }
    if (listen(sockfd, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    // Accept incoming connections
    struct sockaddr_in client;
    socklen_t client_len = sizeof(client);
    int connfd = accept(sockfd, (struct sockaddr *)&client, &client_len);
    if (connfd < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    // Receive message from client
    char buffer[1024];
    recv(connfd, buffer, sizeof(buffer), 0);

    // Broadcast message to all connected clients
    for (int i = 0; i < 3; i++) {
        char buffer[1024];
        int clientfd = accept(sockfd, (struct sockaddr *)&client, &client_len);
        if (clientfd < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }
        recv(clientfd, buffer, sizeof(buffer), 0);
        send(clientfd, buffer, sizeof(buffer), 0);
        close(clientfd);
    }

    // Close the socket
    close(sockfd);
    return 0;
}