//Falcon-180B DATASET v1.0 Category: Networking ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFF_SIZE 1024

void error_handling(char *message) {
    perror(message);
    exit(1);
}

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFF_SIZE];
    int addrlen;
    int maxi;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == 0)
        error_handling("socket failed");

    bzero(&serv_addr, sizeof(serv_addr));
    portno = 8080;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    // Bind
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        error_handling("bind failed");

    // Listen
    if (listen(sockfd, 5) < 0)
        error_handling("listen");

    printf("Server is listening on port %d\n", portno);

    while (1) {
        // Accept a connection
        addrlen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &addrlen);
        if (newsockfd < 0)
            error_handling("accept");

        printf("New connection\n");

        // Send welcome message to client
        send(newsockfd, "Welcome to the server!", strlen("Welcome to the server!"), 0);

        // Receive message from client
        bzero(buffer, BUFF_SIZE);
        maxi = recv(newsockfd, buffer, BUFF_SIZE, 0);
        if (maxi <= 0) {
            printf("Connection closed by client\n");
            close(newsockfd);
            continue;
        }

        // Echo message back to client
        send(newsockfd, buffer, strlen(buffer), 0);

        // Close connection
        close(newsockfd);
    }

    return 0;
}