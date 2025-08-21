//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

int main() {
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    struct hostent *server;
    char buffer[1025];
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(1);
    }
    puts("socket created");

    portno = 8080;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }
    puts("bind done");

    if (listen(sockfd, 5) < 0) {
        perror("listen");
        exit(1);
    }
    puts("listen");

    while (1) {
        cli_addr.sin_family = AF_INET;
        cli_addr.sin_addr.s_addr = INADDR_ANY;
        cli_addr.sin_port = htons(portno);

        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, sizeof(cli_addr));
        if (newsockfd < 0) {
            perror("accept");
            exit(1);
        }
        puts("accept");

        while ((n = read(newsockfd, buffer, 1024)) > 0) {
            buffer[n] = '\0';
            printf("Received message: %s\n", buffer);
            send(newsockfd, buffer, strlen(buffer), 0);
        }
        puts("closing connection");
        close(newsockfd);
    }
    return 0;
}