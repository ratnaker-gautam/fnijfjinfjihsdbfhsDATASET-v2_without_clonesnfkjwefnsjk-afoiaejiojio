//MISTRAL-7B DATASET v1.0 Category: Firewall ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <errno.h>
#include <time.h>

#define PORT 8080
#define MAXLINE 1024
#define BLOCKED_IP "192.168.1.10"

int main() {
    int sockfd, newsockfd, portno, clilen;
    char buffer[MAXLINE];
    struct sockaddr_in serv_addr, cli_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    listen(sockfd, 5);

    printf("Firewall is running on port %d\n", PORT);

    while (1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);

        if (newsockfd < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        getnameinfo((struct sockaddr *) &cli_addr, sizeof(cli_addr), buffer, MAXLINE, 0, 0, NI_NUMERICHOST);
        printf("New connection from %s\n", buffer);

        if (strcmp(buffer, BLOCKED_IP) == 0) {
            close(newsockfd);
            printf("Connection from %s blocked\n", buffer);
            continue;
        }

        bzero(buffer, MAXLINE);
        read(newsockfd, buffer, MAXLINE);
        printf("Received message: %s\n", buffer);

        if (strstr(buffer, "attack") != NULL) {
            close(newsockfd);
            printf("Connection from %s blocked due to suspicious activity\n", buffer);
            continue;
        }

        write(newsockfd, "You are not an attacker! Welcome to my network.\n", strlen("You are not an attacker! Welcome to my network.\n"));
        close(newsockfd);
    }

    close(sockfd);
    return 0;
}