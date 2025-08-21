//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>

#define PORT 8080
#define MAX 1024

int main(int argc, char *argv[]) {
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        printf("Error creating socket\n");
        exit(0);
    }

    printf("Socket created\n");

    memset(&serv_addr, 0, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error binding socket\n");
        exit(0);
    }

    printf("Socket bound\n");

    if (listen(sockfd, 5) < 0) {
        printf("Error listening on socket\n");
        exit(0);
    }

    printf("Socket listening\n");

    while (1) {
        printf("Waiting for client connection...\n");
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, sizeof(cli_addr));

        if (newsockfd < 0) {
            printf("Error accepting connection\n");
            exit(0);
        }

        printf("Connection accepted\n");

        while (1) {
            bzero(buffer, MAX);
            memset(buffer, 0, MAX);

            printf("Waiting for client message...\n");
            if (recv(newsockfd, buffer, MAX, 0) < 0) {
                printf("Error receiving message\n");
                exit(0);
            }

            printf("Message received: %s\n", buffer);

            if (strcmp(buffer, "quit") == 0) {
                printf("Client disconnected\n");
                break;
            }

            printf("Sending message to client...\n");
            send(newsockfd, buffer, strlen(buffer), 0);
        }

        close(newsockfd);
    }

    close(sockfd);

    return 0;
}