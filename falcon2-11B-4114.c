//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>

#define BACKLOG 10
#define PORT 8080

void handle_client(int sockfd) {
    char buffer[1024];
    int n;
    while ((n = recv(sockfd, buffer, 1024, 0)) > 0) {
        printf("Received: %s\n", buffer);
        send(sockfd, buffer, n, 0);
    }
}

int main() {
    int sockfd, portno;
    struct sockaddr_in serv_addr;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) == -1) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sockfd, BACKLOG) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        int newsockfd;
        struct sockaddr_in cli_addr;
        int addrlen = sizeof(cli_addr);

        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &addrlen);

        if (newsockfd == -1) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        handle_client(newsockfd);
    }
}