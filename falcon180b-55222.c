//Falcon-180B DATASET v1.0 Category: Networking ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Socket creation failed.\n");
        exit(1);
    }

    portno = 8080;

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Bind failed.\n");
        exit(1);
    }

    listen(sockfd, 5);

    while (1) {
        printf("Waiting for connection...\n");

        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, sizeof(cli_addr));
        if (newsockfd < 0) {
            printf("Accept failed.\n");
            exit(1);
        }

        printf("Connection established with client.\n");

        while (1) {
            bzero(buffer, 1024);
            fgets(buffer, 1024, stdin);
            send(newsockfd, buffer, strlen(buffer), 0);

            memset(buffer, 0, 1024);
            recv(newsockfd, buffer, 1024, 0);
            printf("Received message: %s\n", buffer);

            if (strcmp(buffer, "bye") == 0) {
                printf("Client disconnected.\n");
                break;
            }
        }

        close(newsockfd);
    }

    return 0;
}