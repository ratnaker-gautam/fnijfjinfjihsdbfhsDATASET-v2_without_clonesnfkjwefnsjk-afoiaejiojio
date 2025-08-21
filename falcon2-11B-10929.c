//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: multiplayer
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netdb.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <netinet/tcp.h>
#include <sys/time.h>

#define PORT 8080
#define MAX_BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, new_fd, n;
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;
    char buffer[MAX_BUFFER_SIZE];

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <hostname>\n", argv[0]);
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, argv[1], &serv_addr.sin_addr) <= 0) {
        fprintf(stderr, "Invalid hostname\n");
        exit(1);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    listen(sockfd, 5);

    while (1) {
        new_fd = accept(sockfd, (struct sockaddr *)&cli_addr, &n);
        if (new_fd < 0) {
            perror("accept");
            continue;
        }

        printf("New client connected from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while (1) {
            bzero(buffer, MAX_BUFFER_SIZE);
            n = recv(new_fd, buffer, MAX_BUFFER_SIZE, 0);
            if (n < 0) {
                perror("recv");
                close(new_fd);
                break;
            }
            printf("Received: %s\n", buffer);

            send(new_fd, buffer, n, 0);
            bzero(buffer, MAX_BUFFER_SIZE);
            n = recv(new_fd, buffer, MAX_BUFFER_SIZE, 0);
            if (n < 0) {
                perror("recv");
                close(new_fd);
                break;
            }
            printf("Received: %s\n", buffer);
        }

        close(new_fd);
    }

    close(sockfd);
    return 0;
}