//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>

#define PORT 12345

int main() {
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    int clilen;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket failed");
        exit(1);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) == -1) {
        perror("bind failed");
        exit(1);
    }

    listen(sockfd, 5);

    while (1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd == -1) {
            perror("accept failed");
            exit(1);
        }

        printf("Connected by client with address: %s\n", inet_ntoa(cli_addr.sin_addr));

        char buffer[1024];
        bzero(buffer, 1024);

        while (1) {
            recv(newsockfd, buffer, sizeof(buffer), 0);
            if (strstr(buffer, "quit")!= NULL) {
                break;
            }
            send(newsockfd, buffer, sizeof(buffer), 0);
        }

        close(newsockfd);
    }

    close(sockfd);
    return 0;
}