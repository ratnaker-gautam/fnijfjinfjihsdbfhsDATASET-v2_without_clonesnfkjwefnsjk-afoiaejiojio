//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/time.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, opt = TRUE, addrlen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1025];
    fd_set readfds;

    if(argc!= 2) {
        printf("Usage:./server <IP address>\n");
        exit(0);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if(sockfd < 0) {
        printf("Socket creation failed\n");
        exit(0);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    inet_pton(AF_INET, argv[1], &serv_addr.sin_addr);
    serv_addr.sin_port = htons(PORT);

    if(bind(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Bind failed\n");
        exit(0);
    }

    if(listen(sockfd, BACKLOG) < 0) {
        printf("Listen failed\n");
        exit(0);
    }

    printf("Server is listening...\n");

    FD_ZERO(&readfds);
    FD_SET(sockfd, &readfds);

    while(TRUE) {
        int maxfd = sockfd;
        int retval;

        retval = select(maxfd+1, &readfds, NULL, NULL, NULL);

        if(retval == -1) {
            printf("Select error\n");
            exit(0);
        }

        if(FD_ISSET(sockfd, &readfds)) {
            addrlen = sizeof(cli_addr);
            newsockfd = accept(sockfd, (struct sockaddr*)&cli_addr, &addrlen);

            if(newsockfd < 0) {
                printf("Accept failed\n");
                exit(0);
            }

            printf("Connection established with %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

            FD_SET(newsockfd, &readfds);
        }

        for(int i=0; i<=maxfd; i++) {
            if(FD_ISSET(i, &readfds)) {
                if(i == sockfd) {
                    continue;
                }

                bzero(buffer, 1025);
                retval = recv(i, buffer, 1024, 0);

                if(retval <= 0) {
                    printf("Client disconnected\n");
                    close(i);
                    FD_CLR(i, &readfds);
                } else {
                    buffer[retval] = '\0';
                    printf("Received message: %s\n", buffer);
                }
            }
        }
    }

    return 0;
}