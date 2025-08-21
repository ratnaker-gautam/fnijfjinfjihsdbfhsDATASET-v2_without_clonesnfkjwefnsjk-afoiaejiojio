//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: systematic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netdb.h>

#define BUFF_SIZE 1024
#define PORT 8080
#define SERVER_ADDR "127.0.0.1"

int main() {
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    struct hostent *server;
    char buff[BUFF_SIZE];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket\n");
        exit(0);
    }

    // Set server address
    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(SERVER_ADDR);
    serv_addr.sin_port = htons(PORT);

    // Bind socket to server address
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error binding socket\n");
        exit(0);
    }

    // Listen for incoming connections
    listen(sockfd, 5);

    // Accept incoming connections
    while (1) {
        printf("Waiting for connection...\n");
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, sizeof(cli_addr));
        if (newsockfd < 0) {
            printf("Error accepting connection\n");
            exit(0);
        }

        // Send welcome message to client
        send(newsockfd, "Welcome to the server!\n", strlen("Welcome to the server!\n"), 0);

        // Receive data from client
        memset(buff, 0, BUFF_SIZE);
        recv(newsockfd, buff, BUFF_SIZE, 0);
        printf("Received data: %s\n", buff);

        // Send response to client
        strcat(buff, "Response from server");
        send(newsockfd, buff, strlen(buff), 0);

        // Close connection with client
        close(newsockfd);
    }

    return 0;
}