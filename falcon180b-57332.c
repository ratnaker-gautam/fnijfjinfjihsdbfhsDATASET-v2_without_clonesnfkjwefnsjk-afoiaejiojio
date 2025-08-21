//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, portno, clilen, ret;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFFER_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    portno = 8080;

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    ret = bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
    if (ret < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    while (1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        printf("Connection accepted\n");

        char hostname[NI_MAXHOST];
        char service[NI_MAXSERV];
        memset(hostname, 0, NI_MAXHOST);
        memset(service, 0, NI_MAXSERV);

        ret = getnameinfo((struct sockaddr *)&cli_addr, sizeof(cli_addr), hostname, NI_MAXHOST, service, NI_MAXSERV, 0);
        if (ret == 0) {
            printf("Connection from %s:%s\n", hostname, service);
        } else {
            printf("Connection from unknown host\n");
        }

        send(newsockfd, "Welcome to the server!\n", strlen("Welcome to the server!\n"), 0);

        while (1) {
            memset(buffer, 0, BUFFER_SIZE);
            ret = recv(newsockfd, buffer, BUFFER_SIZE, 0);
            if (ret <= 0) {
                if (ret == 0) {
                    printf("Connection closed by client\n");
                } else {
                    printf("Receive failed: %s\n", strerror(errno));
                }
                break;
            }

            printf("Received message: %s\n", buffer);

            send(newsockfd, "Echo: ", strlen("Echo: "), 0);
            send(newsockfd, buffer, strlen(buffer), 0);
        }

        close(newsockfd);
    }

    return 0;
}