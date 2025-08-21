//Falcon-180B DATASET v1.0 Category: Firewall ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#include <fcntl.h>

#define BUFF_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, new_socket;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFF_SIZE];
    int addrlen = sizeof(cli_addr);
    int val = 1;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(1);
    }

    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &val, sizeof(val));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    if (listen(sockfd, 5) < 0) {
        perror("listen");
        exit(1);
    }

    while (1) {
        printf("Waiting for connections...\n");
        new_socket = accept(sockfd, (struct sockaddr *)&cli_addr, (socklen_t*)&addrlen);
        if (new_socket < 0) {
            perror("accept");
            exit(1);
        }

        printf("Connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while (1) {
            memset(buffer, 0, BUFF_SIZE);
            if (recv(new_socket, buffer, BUFF_SIZE, 0) <= 0) {
                break;
            }

            for (int i = 0; i < strlen(buffer); i++) {
                if (!isprint(buffer[i])) {
                    send(new_socket, "Invalid character detected.\n", 29, 0);
                    break;
                }
            }
        }

        close(new_socket);
        printf("Connection closed.\n");
    }

    return 0;
}