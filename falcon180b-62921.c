//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX 100

int main() {
    int sockfd, newsockfd, addrlen, clientlen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        printf("Error in socket creation\n");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error in binding\n");
        exit(2);
    }

    listen(sockfd, 5);
    addrlen = sizeof(cli_addr);
    puts("Server is listening...");

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, (socklen_t*)&addrlen);

        if (newsockfd < 0) {
            printf("Error in accept\n");
            exit(3);
        }

        puts("Connection accepted");

        while (1) {
            bzero(buffer, MAX);
            fgets(buffer, MAX, stdin);

            send(newsockfd, buffer, strlen(buffer), 0);

            if (strcmp(buffer, "bye") == 0) {
                printf("Client disconnected\n");
                close(newsockfd);
                break;
            }
        }
    }

    close(sockfd);
    return 0;
}