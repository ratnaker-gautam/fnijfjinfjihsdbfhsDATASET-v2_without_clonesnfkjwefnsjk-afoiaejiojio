//MISTRAL-7B DATASET v1.0 Category: Chat server ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAXLINE 1024

int main(int argc, char const *argv[])
{
    int sockfd, newsockfd, clientlen;
    struct sockaddr_in serveraddr, clientaddr;
    char buffer[MAXLINE], clientsock[INET_ADDRSTRLEN];

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    serveraddr.sin_family = AF_INET;
    serveraddr.sin_addr.s_addr = INADDR_ANY;
    serveraddr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    puts("Listening...");

    while (1) {
        clientlen = sizeof(clientaddr);
        newsockfd = accept(sockfd, (struct sockaddr *)&clientaddr, &clientlen);
        getnameinfo((struct sockaddr *)&clientaddr, sizeof(clientaddr), clientsock, sizeof(clientsock), 0);
        printf("New connection from %s\n", clientsock);

        while (1) {
            memset(buffer, '\0', MAXLINE);
            int n = recv(newsockfd, buffer, MAXLINE, 0);
            if (n > 0) {
                printf("Received: %s\n", buffer);
                for (int i = 0; i < strlen(buffer); i++) {
                    buffer[i] = toupper(buffer[i]);
                }
                send(newsockfd, buffer, strlen(buffer), 0);
            } else if (n == 0) {
                puts("Client disconnected");
                close(newsockfd);
                break;
            } else {
                perror("recv");
                close(newsockfd);
                exit(EXIT_FAILURE);
            }
        }
    }

    close(sockfd);
    return 0;
}