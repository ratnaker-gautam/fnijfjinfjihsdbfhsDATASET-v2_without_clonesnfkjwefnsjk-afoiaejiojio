//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];
    int n;
    int addrlen = sizeof(cli_addr);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == 0) {
        printf("Error in socket creation");
        exit(1);
    }

    portno = 8080;

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr));
    printf("Server listening on port %d\n", portno);

    listen(sockfd, 5);

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &addrlen);
        if (newsockfd < 0) {
            printf("Error in accept");
            exit(1);
        }

        printf("Connection with client established\n");

        while (1) {
            bzero(buffer, sizeof(buffer));
            n = read(newsockfd, buffer, sizeof(buffer));
            if (n < 0) {
                printf("Error in read");
                exit(1);
            }

            buffer[n] = '\0';
            printf("Message received from client: %s", buffer);

            if (strcmp(buffer, "EXIT") == 0) {
                printf("Client disconnected\n");
                close(newsockfd);
                break;
            }

            write(newsockfd, buffer, strlen(buffer));
        }
    }

    close(sockfd);
    return 0;
}