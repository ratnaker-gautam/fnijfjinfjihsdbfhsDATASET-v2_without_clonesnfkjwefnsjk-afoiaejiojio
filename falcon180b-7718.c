//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, len;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFFER_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        printf("Error in socket creation");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error in binding");
        exit(1);
    }

    listen(sockfd, 5);

    while (1) {
        len = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, (socklen_t*)&len);

        if (newsockfd < 0) {
            printf("Error in accepting");
            exit(1);
        }

        printf("Connection established with client on port %d\n", ntohs(cli_addr.sin_port));

        while (1) {
            bzero(buffer, BUFFER_SIZE);
            fgets(buffer, BUFFER_SIZE, stdin);
            send(newsockfd, buffer, strlen(buffer), 0);

            bzero(buffer, BUFFER_SIZE);
            recv(newsockfd, buffer, BUFFER_SIZE, 0);

            if (strcmp(buffer, "exit") == 0) {
                printf("Client disconnected\n");
                close(newsockfd);
                break;
            } else {
                printf("Received message: %s\n", buffer);
            }
        }
    }

    close(sockfd);
    return 0;
}