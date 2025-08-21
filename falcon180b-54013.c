//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <errno.h>

#define MAX_LINE 1024
#define MAX_BACKLOG 5

int main(int argc, char **argv) {
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int opt = 1;
    int addrlen = sizeof(struct sockaddr_in);
    char buffer[MAX_LINE];

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_socket == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(listen_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr))) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(listen_socket, MAX_BACKLOG)) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        memset(buffer, 0, MAX_LINE);
        printf("Waiting for connection...\n");
        client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen);

        if (client_socket == -1) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("Connection established with %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1) {
            bzero(buffer, MAX_LINE);
            fgets(buffer, MAX_LINE, stdin);
            send(client_socket, buffer, strlen(buffer), 0);

            memset(buffer, 0, MAX_LINE);
            recv(client_socket, buffer, MAX_LINE, 0);
            printf("Client: %s", buffer);

            if (strcmp(buffer, "exit") == 0) {
                break;
            }
        }

        close(client_socket);
    }

    return 0;
}