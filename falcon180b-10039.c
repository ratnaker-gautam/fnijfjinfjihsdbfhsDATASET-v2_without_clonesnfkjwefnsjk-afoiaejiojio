//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define MAX 100

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, clilen, len;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("socket failed");
        exit(1);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("bind failed");
        exit(1);
    }

    listen(sockfd, 5);
    clilen = sizeof(cli_addr);
    puts("Waiting for connections...");

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (newsockfd < 0) {
            printf("accept failed");
            exit(1);
        }

        puts("Connection established");
        send(newsockfd, "Welcome to the post-apocalyptic world!", strlen("Welcome to the post-apocalyptic world!"), 0);

        while (1) {
            bzero(buffer, MAX);
            len = recv(newsockfd, buffer, MAX, 0);
            if (len < 0) {
                printf("recv failed");
                exit(1);
            }

            if (len == 0) {
                printf("Client disconnected");
                break;
            }

            printf("Received message: %s", buffer);

            if (strcmp(buffer, "quit") == 0) {
                send(newsockfd, "Goodbye, survivor!", strlen("Goodbye, survivor!"), 0);
                break;
            }
        }

        close(newsockfd);
    }

    close(sockfd);
    return 0;
}