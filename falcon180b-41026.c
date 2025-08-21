//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define MAX_LINE 1024
#define SERVER_NAME "localhost"

int main(int argc, char *argv[]) {
    int sockfd;
    int newsockfd;
    int addrlen;
    struct sockaddr_in serv_addr;
    struct sockaddr_in cli_addr;
    char buffer[MAX_LINE];
    char *hostname = SERVER_NAME;
    int portno = PORT;

    // create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("socket failed\n");
        exit(1);
    }

    // set server address
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    // bind socket to address
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("bind failed\n");
        exit(1);
    }

    // listen for incoming connections
    if (listen(sockfd, BACKLOG) < 0) {
        printf("listen failed\n");
        exit(1);
    }

    while (TRUE) {
        // accept incoming connection
        addrlen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &addrlen);
        if (newsockfd < 0) {
            printf("accept failed\n");
            exit(1);
        }

        // receive message from client
        memset(buffer, 0, MAX_LINE);
        if (recv(newsockfd, buffer, MAX_LINE, 0) < 0) {
            printf("recv failed\n");
            exit(1);
        }
        printf("Received message: %s\n", buffer);

        // send message to client
        strcpy(buffer, "Hello client!");
        if (send(newsockfd, buffer, strlen(buffer), 0) < 0) {
            printf("send failed\n");
            exit(1);
        }

        // close connection
        close(newsockfd);
    }

    return 0;
}