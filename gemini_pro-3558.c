//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: interoperable
/* A simple TCP/IP echo server */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080

int main() {
    int sockfd, newsockfd, portno;
    socklen_t clilen;
    char buffer[256];
    struct sockaddr_in serv_addr, cli_addr;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(1);
    }

    portno = PORT;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(sockfd, 5) == -1) {
        perror("listen");
        exit(1);
    }

    printf("Server is listening on port %d\n", portno);

    while (1) {
        clilen = sizeof(cli_addr);

        if ((newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen)) == -1) {
            perror("accept");
            exit(1);
        }

        printf("Connection accepted from %s:%d\n",
               inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while (1) {
            bzero(buffer, 256);

            if (read(newsockfd, buffer, 255) == -1) {
                perror("read");
                exit(1);
            }

            if (strcmp(buffer, "exit") == 0) {
                printf("Client has requested to exit\n");
                break;
            }

            printf("Received message: %s\n", buffer);

            if (write(newsockfd, buffer, strlen(buffer)) == -1) {
                perror("write");
                exit(1);
            }
        }

        close(newsockfd);
    }

    close(sockfd);

    return 0;
}