//Falcon-180B DATASET v1.0 Category: Networking ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <netdb.h>

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, portno, clilen, ret, sd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];
    char *message = "Welcome to the server!";

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    printf("Socket created\n");

    // Set up server address structure
    portno = 8080;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    // Bind to local address
    ret = bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
    if (ret == -1) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    printf("Server bound to port %d\n", portno);

    // Listen for incoming connections
    ret = listen(sockfd, 5);
    if (ret == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Server is listening\n");

    // Accept a connection
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (newsockfd == -1) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    printf("Connection accepted\n");

    // Send welcome message
    ret = send(newsockfd, message, strlen(message), 0);
    if (ret == -1) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    printf("Welcome message sent\n");

    // Receive data from client
    ret = recv(newsockfd, buffer, 1024, 0);
    if (ret == -1) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    printf("Data received: %s\n", buffer);

    // Close connections
    close(newsockfd);
    close(sockfd);

    return 0;
}