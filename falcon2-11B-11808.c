//Falcon2-11B DATASET v1.0 Category: Networking ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sockfd, connfd;
    struct sockaddr_in serv_addr, cli_addr;
    int addrlen = sizeof(serv_addr);
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error opening socket");
        return 1;
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error on binding");
        return 1;
    }

    if (listen(sockfd, 5) < 0) {
        perror("Error on listen");
        return 1;
    }

    while (1) {
        connfd = accept(sockfd, (struct sockaddr *) &cli_addr, (socklen_t *) &addrlen);
        if (connfd < 0) {
            perror("Error on accept");
            continue;
        }

        printf("Connected by client with address: %s\n", inet_ntoa(cli_addr.sin_addr));

        while (1) {
            bzero(buffer, 1024);
            int n = read(connfd, buffer, 1024);
            if (n < 0) {
                perror("Error reading from socket");
                close(connfd);
                break;
            } else if (n == 0) {
                printf("Client disconnected\n");
                close(connfd);
                break;
            }

            buffer[n] = '\0';
            printf("Received message: %s\n", buffer);
            send(connfd, buffer, strlen(buffer), 0);
        }

        close(connfd);
    }

    close(sockfd);
    return 0;
}