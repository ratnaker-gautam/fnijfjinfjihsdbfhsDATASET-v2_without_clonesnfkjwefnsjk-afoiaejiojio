//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SERVER_PORT 8080
#define BUFFER_SIZE 1024

void error_handling(char* message);

int main(int argc, char* argv[]) {
    int sockfd, new_socket;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFFER_SIZE];
    int n;
    int maxfd;
    fd_set readfds;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        error_handling("socket failed");
        exit(1);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(SERVER_PORT);

    if (bind(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        error_handling("bind failed");
        exit(1);
    }

    if (listen(sockfd, 5) < 0) {
        error_handling("listen failed");
        exit(1);
    }

    FD_ZERO(&readfds);
    FD_SET(sockfd, &readfds);
    maxfd = sockfd;

    while (1) {
        readfds = readfds;
        if (select(maxfd + 1, &readfds, NULL, NULL, NULL) == -1) {
            error_handling("select failed");
            exit(1);
        }

        for (int i = 0; i <= maxfd; i++) {
            if (FD_ISSET(i, &readfds)) {
                if (i == sockfd) {
                    new_socket = accept(sockfd, (struct sockaddr*)&cli_addr, sizeof(cli_addr));
                    if (new_socket < 0) {
                        error_handling("accept failed");
                        exit(1);
                    }
                    FD_SET(new_socket, &readfds);
                    if (new_socket > maxfd) {
                        maxfd = new_socket;
                    }
                } else {
                    n = recv(i, buffer, BUFFER_SIZE, 0);
                    if (n <= 0) {
                        close(i);
                        FD_CLR(i, &readfds);
                        continue;
                    }
                    send(i, buffer, n, 0);
                }
            }
        }
    }

    return 0;
}

void error_handling(char* message) {
    perror(message);
    exit(1);
}