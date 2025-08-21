//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

void error_handling(char *message);

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, clilen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
        error_handling("socket failed");

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        error_handling("bind failed");

    listen(sockfd, 5);
    clilen = sizeof(cli_addr);

    while (1) {
        printf("Waiting for connection...\n");
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (newsockfd < 0)
            error_handling("accept failed");

        printf("Connection established with client\n");

        while (1) {
            bzero(buffer, 1024);
            fgets(buffer, 1024, stdin);
            send(newsockfd, buffer, strlen(buffer), 0);

            bzero(buffer, 1024);
            recv(newsockfd, buffer, 1024, 0);
            printf("Received message from client: %s\n", buffer);

            if (strcmp(buffer, "exit") == 0) {
                printf("Client disconnected\n");
                close(newsockfd);
                break;
            }
        }
    }

    close(sockfd);
    return 0;
}

void error_handling(char *message) {
    perror(message);
    exit(1);
}