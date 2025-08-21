//Falcon-180B DATASET v1.0 Category: Networking ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX 100

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, portno, clilen, i, j, sd;
    char buffer[MAX];
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Socket creation failed\n");
        exit(0);
    }

    puts("Socket created");

    // Set options on the socket
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        printf("setsockopt() failed\n");
        exit(0);
    }
    puts("setsockopt() done");

    // Fill in the server information
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    // Bind the server socket
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Bind failed\n");
        exit(0);
    }

    puts("Bind done");

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        printf("Listen failed\n");
        exit(0);
    }

    puts("Listen done");

    // Accept a connection
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (newsockfd < 0) {
        printf("Accept failed\n");
        exit(0);
    }

    puts("Connection accepted");

    // Send welcome message to the client
    send(newsockfd, "Welcome to the server\n", strlen("Welcome to the server\n"), 0);

    // Receive message from client
    bzero(buffer, MAX);
    sd = recv(newsockfd, buffer, MAX, 0);
    if (sd < 0) {
        printf("Receive failed\n");
        exit(0);
    }

    printf("Received message: %s", buffer);

    // Close the socket
    close(newsockfd);
    close(sockfd);

    return 0;
}