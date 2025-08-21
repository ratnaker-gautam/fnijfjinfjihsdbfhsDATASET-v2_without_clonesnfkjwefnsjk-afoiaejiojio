//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

int main() {
    int sockfd, portno, clilen, n;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[256];

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    portno = 8080;
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    while (1) {
        clilen = sizeof(cli_addr);
        if ((clilen = sizeof(cli_addr)) == 0)
            continue;

        if ((n = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen)) < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        printf("Connection established with %s\n", inet_ntoa(cli_addr.sin_addr));

        while ((n = recv(sockfd, buffer, 256, 0)) > 0) {
            printf("Received: %s\n", buffer);
            send(sockfd, buffer, n, 0);
        }

        close(sockfd);
        break;
    }

    close(sockfd);
    return 0;
}