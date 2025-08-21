//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX 100

// Function to create socket
int create_socket(int port) {
    int sockfd;
    struct sockaddr_in serv_addr;
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(port);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);
    return sockfd;
}

// Function to accept connection and receive message from client
void accept_connection(int sockfd) {
    int newsockfd;
    struct sockaddr_in cli_addr;
    socklen_t clilen;
    char buffer[MAX];

    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (newsockfd < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    bzero(buffer, MAX);
    if (recv(newsockfd, buffer, MAX, 0) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    printf("Message received from client: %s\n", buffer);
    close(newsockfd);
}

// Main function
int main() {
    int sockfd;
    sockfd = create_socket(8080);
    while (1) {
        accept_connection(sockfd);
    }
    return 0;
}