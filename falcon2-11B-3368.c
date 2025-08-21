//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>

#define PORT 8080

int main() {
    int sockfd, len, n;
    struct sockaddr_in serv_addr, cli_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    listen(sockfd, 5);

    cli_addr.sin_family = AF_INET;
    cli_addr.sin_port = htons(PORT);
    cli_addr.sin_addr.s_addr = INADDR_ANY;

    len = sizeof(cli_addr);
    sockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &len);
    if (sockfd < 0) {
        perror("ERROR on accept");
        exit(1);
    }

    n = recv(sockfd, (char *) &cli_addr, sizeof(cli_addr), 0);
    if (n < 0) {
        perror("ERROR receiving");
        exit(1);
    }

    printf("Client address: %s\n", inet_ntoa(cli_addr.sin_addr));
    close(sockfd);

    return 0;
}