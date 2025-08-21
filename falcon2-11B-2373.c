//Falcon2-11B DATASET v1.0 Category: Firewall ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <arpa/inet.h>
#include <string.h>
#include <netdb.h>
#include <errno.h>

#define PORT 5000
#define MAXLINE 4096

int main() {
    int sockfd, new_sockfd, valread;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAXLINE];
    int n;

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

    while (1) {
        new_sockfd = accept(sockfd, (struct sockaddr *) &cli_addr, (socklen_t*) &n);
        if (new_sockfd < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        bzero(buffer, MAXLINE);
        valread = read(new_sockfd, buffer, MAXLINE);
        if (valread < 0) {
            perror("ERROR reading from socket");
            exit(1);
        }

        printf("Received: %s\n", buffer);

        n = write(new_sockfd, "Hello, world!\n", 13);
        if (n < 0) {
            perror("ERROR writing to socket");
            exit(1);
        }

        close(new_sockfd);
    }

    close(sockfd);
    return 0;
}