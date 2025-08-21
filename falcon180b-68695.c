//Falcon-180B DATASET v1.0 Category: Chat server ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>

#define TRUE   1
#define FALSE  0
#define PORT 8888
#define BACKLOG 10

int main(int argc, char *argv[]) {
    int listenfd, connfd, new_socket;
    struct sockaddr_in serv_addr, cli_addr;
    int opt = TRUE;
    int addrlen = sizeof(cli_addr);
    char buffer[1024];

    if ((listenfd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(listenfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(listenfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(listenfd, BACKLOG) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Chat Server is running on port %d\n", PORT);

    while (TRUE) {
        if ((new_socket = accept(listenfd, (struct sockaddr *)&cli_addr, (socklen_t*)&addrlen)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("New connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while (TRUE) {
            memset(buffer, 0, sizeof(buffer));

            if (recv(new_socket, buffer, sizeof(buffer), 0) <= 0) {
                printf("Connection closed by client\n");
                close(new_socket);
                break;
            }

            printf("Received message: %s", buffer);

            send(new_socket, buffer, strlen(buffer), 0);
        }
    }

    return 0;
}