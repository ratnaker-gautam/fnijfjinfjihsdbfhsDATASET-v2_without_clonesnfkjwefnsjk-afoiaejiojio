//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sockfd, valread, n;
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;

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
    printf("Listening on port %d...\n", PORT);

    while (1) {
        socklen_t clilen = sizeof(cli_addr);
        sockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (sockfd < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        printf("Connection accepted from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while ((valread = recv(sockfd, &n, sizeof(n), 0)) > 0) {
            printf("Received %d bytes from client\n", valread);
        }

        printf("Closing connection...\n");
        close(sockfd);
    }

    return 0;
}