//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>

#define PORT 8080
#define MAX 1024

void error_handling(char *message);

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, addrlen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        error_handling("Error opening socket");
    }

    bzero(&serv_addr, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        error_handling("Error binding socket");
    }

    listen(sockfd, 5);

    printf("Server is listening on port %d\n", PORT);

    while (1) {
        addrlen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &addrlen);

        if (newsockfd < 0) {
            error_handling("Error accepting connection");
        }

        printf("Connection accepted from IP address: %s\n", inet_ntoa(cli_addr.sin_addr));

        while (1) {
            bzero(buffer, MAX);
            fgets(buffer, MAX, stdin);

            if (send(newsockfd, buffer, strlen(buffer), 0) < 0) {
                error_handling("Error sending data");
            }

            if (strcmp(buffer, "exit") == 0) {
                break;
            }

            bzero(buffer, MAX);
            if (recv(newsockfd, buffer, MAX, 0) < 0) {
                error_handling("Error receiving data");
            }

            printf("Client message: %s\n", buffer);
        }

        close(newsockfd);
    }

    close(sockfd);

    return 0;
}

void error_handling(char *message) {
    perror(message);
    exit(1);
}