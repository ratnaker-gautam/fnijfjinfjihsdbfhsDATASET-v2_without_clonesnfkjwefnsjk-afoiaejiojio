//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <errno.h>

#define BUFFER_SIZE 1024

void error_handling(char *message);

int main(int argc, char *argv[]) {
    int sockfd, new_socket, addrlen, valread, sd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFFER_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        error_handling("socket failed");
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        error_handling("bind failed");
    }

    if (listen(sockfd, 5) < 0) {
        error_handling("listen");
    }

    while (1) {
        addrlen = sizeof(cli_addr);
        new_socket = accept(sockfd, (struct sockaddr *)&cli_addr, (socklen_t*)&addrlen);
        if (new_socket < 0) {
            error_handling("accept");
        }

        printf("New connection, socket fd is %d\n", new_socket);

        while (1) {
            valread = read(new_socket, buffer, BUFFER_SIZE);
            if (valread <= 0) {
                break;
            }

            write(new_socket, buffer, strlen(buffer));
        }

        close(new_socket);
    }

    close(sockfd);
    return 0;
}

void error_handling(char *message) {
    perror(message);
    exit(0);
}