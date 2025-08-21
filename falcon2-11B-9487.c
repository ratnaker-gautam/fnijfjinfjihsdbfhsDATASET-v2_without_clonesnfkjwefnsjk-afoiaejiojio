//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: brave
#include <stdio.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[256];
    char name[256] = "Client";

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    portno = 12345; // choose any port number

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    listen(sockfd, 5); // maximum backlog of 5 connections

    cli_addr.sin_family = AF_INET;
    cli_addr.sin_port = htons(portno);

    n = sizeof(cli_addr);
    sockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &n);

    printf("Connected to server: %s\n", inet_ntoa(cli_addr.sin_addr));

    while (1) {
        n = recv(sockfd, buffer, 256, 0);
        if (n < 0) {
            perror("ERROR receiving");
            exit(1);
        }

        printf("Server: %s\n", buffer);

        n = send(sockfd, buffer, 256, 0);
        if (n < 0) {
            perror("ERROR sending");
            exit(1);
        }
    }

    close(sockfd);
    return 0;
}