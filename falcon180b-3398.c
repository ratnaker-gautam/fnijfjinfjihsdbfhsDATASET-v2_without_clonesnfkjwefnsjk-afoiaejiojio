//Falcon-180B DATASET v1.0 Category: Email Client ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;
    int addrlen = sizeof(cli_addr);
    char buffer[1025];

    printf("Starting Email Client\n");

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        perror("Error opening socket");
        exit(1);
    }

    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));

    listen(sockfd, 5);

    while (1) {
        printf("Waiting for connection...\n");

        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, (socklen_t*)&addrlen);

        if (newsockfd < 0) {
            perror("Error on accept");
            exit(1);
        }

        printf("Connection established with %s : %d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while (1) {
            bzero(buffer, 1025);
            fgets(buffer, 1024, stdin);

            send(newsockfd, buffer, strlen(buffer), 0);

            if (strstr(buffer, "quit")) {
                printf("Client disconnected\n");
                close(newsockfd);
                break;
            }

            bzero(buffer, 1025);
            recv(newsockfd, buffer, 1024, 0);

            printf("Received message: %s", buffer);
        }
    }

    return 0;
}