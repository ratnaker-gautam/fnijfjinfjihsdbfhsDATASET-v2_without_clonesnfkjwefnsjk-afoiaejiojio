//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>
#include <netdb.h>

#define BUF_SIZE 1024 // buffer size
#define PORT 8080 // port number

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, len;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUF_SIZE];
    int con = 0;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);
    printf("Server is listening...\n");

    while (1) {
        printf("Waiting for connection...\n");
        len = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &len);
        if (newsockfd < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        } else {
            printf("New client connected\n");
        }

        while (con!= 1) {
            bzero(buffer, BUF_SIZE);
            printf("Enter message to send: ");
            fgets(buffer, BUF_SIZE, stdin);
            send(newsockfd, buffer, strlen(buffer), 0);
            printf("Message sent\n");
            bzero(buffer, BUF_SIZE);
            recv(newsockfd, buffer, BUF_SIZE, 0);
            printf("Message received: %s\n", buffer);

            if (strcmp(buffer, "quit") == 0) {
                con = 1;
                printf("Connection closed\n");
            }
        }

        close(newsockfd);
    }

    return 0;
}