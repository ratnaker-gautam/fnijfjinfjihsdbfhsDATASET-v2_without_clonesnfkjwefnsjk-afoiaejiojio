//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: intelligent
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 1234

void handle_client(int sockfd) {
    char buf[1024];
    ssize_t bytes_read;

    while ((bytes_read = recv(sockfd, buf, sizeof(buf), 0)) > 0) {
        send(sockfd, buf, bytes_read, 0);
    }

    close(sockfd);
}

int main() {
    int listen_sockfd, conn_sockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;

    listen_sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_sockfd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(listen_sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    if (listen(listen_sockfd, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        conn_sockfd = accept(listen_sockfd, (struct sockaddr *) &cli_addr, (socklen_t *) &portno);
        if (conn_sockfd < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        handle_client(conn_sockfd);
    }

    return 0;
}