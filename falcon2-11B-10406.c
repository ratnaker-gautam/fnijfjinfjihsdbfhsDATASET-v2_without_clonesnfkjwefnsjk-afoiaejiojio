//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define BACKLOG 5
#define MAX_LINE 100

int main() {

    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    struct sockaddr_in cli_addr;

    char buffer[MAX_LINE];
    char *host_name = "127.0.0.1";
    int host_port = 8080;

    /* Create socket */
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    /* Set socket options */
    int opt = 1;
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(int));

    /* Fill in the structure serv_addr */
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(host_name);
    serv_addr.sin_port = htons(host_port);

    /* Bind socket to a port */
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    /* Listen for incoming connections */
    listen(sockfd, BACKLOG);

    printf("Listening on port %d\n", ntohs(serv_addr.sin_port));

    while(1) {

        /* Accept a connection */
        cli_addr.sin_family = AF_INET;
        cli_addr.sin_addr.s_addr = INADDR_ANY;
        cli_addr.sin_port = htons(0);
        socklen_t clilen = sizeof(cli_addr);

        int newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);

        if (newsockfd < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        /* Receive data from client */
        n = recv(newsockfd, buffer, MAX_LINE, 0);

        if (n < 0) {
            perror("ERROR reading from socket");
            exit(1);
        }

        if (n == 0) {
            printf("Client %s closed the connection.\n", inet_ntoa(serv_addr.sin_addr));
            exit(0);
        }

        printf("Received %d bytes from client: '%s'\n", n, buffer);

        /* Send data to client */
        send(newsockfd, "Hello from server", 16, 0);

        close(newsockfd);
    }
}