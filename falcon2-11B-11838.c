//Falcon2-11B DATASET v1.0 Category: Building a FTP Client ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sockfd, portno, newsockfd, n;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];

    if ( (sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(1234);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) == -1) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sockfd, 3) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, (socklen_t*) &n);
        if (newsockfd < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        while ((n = read(newsockfd, buffer, 1024)) > 0) {
            write(sockfd, buffer, n);
            printf("Received %d bytes from client: %s\n", n, buffer);
        }

        if (close(newsockfd) == -1) {
            perror("close");
            exit(EXIT_FAILURE);
        }
    }

    return 0;
}