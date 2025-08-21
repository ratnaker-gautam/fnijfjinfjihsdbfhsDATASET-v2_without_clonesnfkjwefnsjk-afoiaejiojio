//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    int clilen = sizeof(cli_addr);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    portno = PORT;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    listen(sockfd, 5);

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        char buffer[256];
        bzero(buffer, sizeof(buffer));

        while (1) {
            int n = read(newsockfd, buffer, sizeof(buffer));
            if (n < 0) {
                perror("ERROR reading from socket");
                exit(1);
            }
            if (n == 0) {
                break;
            }

            printf("Received: %s\n", buffer);

            char response[256];
            sprintf(response, "Hello, world!\n");

            n = write(newsockfd, response, sizeof(response));
            if (n < 0) {
                perror("ERROR writing to socket");
                exit(1);
            }
        }

        close(newsockfd);
    }

    close(sockfd);
    return 0;
}