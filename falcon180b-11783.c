//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>

#define MAX_LINE 1024
#define PORT "8080"

void die(const char *s) {
    perror(s);
    exit(1);
}

int main(int argc, char **argv) {
    int sockfd, newsockfd, clilen, addrlen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX_LINE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1)
        die("socket failed");

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(atoi(PORT));

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        die("bind failed");

    listen(sockfd, 5);
    clilen = sizeof(cli_addr);
    puts("Server is listening...");

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (newsockfd < 0)
            die("accept failed");

        puts("New connection");
        send(newsockfd, "Welcome to the server!", strlen("Welcome to the server! "), 0);

        while (1) {
            bzero(buffer, MAX_LINE);
            int n = recv(newsockfd, buffer, MAX_LINE, 0);
            if (n <= 0) break;
            buffer[n] = '\0';
            printf("Received message: %s\n", buffer);

            send(newsockfd, buffer, strlen(buffer), 0);
        }

        close(newsockfd);
    }

    return 0;
}