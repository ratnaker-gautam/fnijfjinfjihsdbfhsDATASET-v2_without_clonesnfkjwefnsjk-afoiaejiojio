//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char **argv) {
    int sockfd, new_sockfd;
    struct sockaddr_in serv_addr, cli_addr;
    int n, addrlen = sizeof(serv_addr);

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    if (listen(sockfd, 3) < 0) {
        perror("ERROR on listening");
        exit(1);
    }

    while (1) {
        if ((new_sockfd = accept(sockfd, (struct sockaddr *) &cli_addr, (socklen_t *) &addrlen)) < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        printf("Got connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        if ((n = send(new_sockfd, "Hello, World!", 13, 0)) < 0) {
            perror("ERROR on send");
            exit(1);
        }

        if (close(new_sockfd) < 0) {
            perror("ERROR on closing");
            exit(1);
        }
    }

    return 0;
}