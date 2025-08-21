//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define MAX_LINE 1024
#define PROXY_PORT 8080

int main(int argc, char *argv[]) {
    int proxy_socket, client_socket, server_socket;
    struct sockaddr_in proxy_addr, client_addr, server_addr;
    int addrlen;
    char buffer[MAX_LINE];

    if (argc!= 2) {
        printf("Usage: %s <server_address>\n", argv[0]);
        exit(1);
    }

    if ((proxy_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    proxy_addr.sin_family = AF_INET;
    proxy_addr.sin_port = htons(PROXY_PORT);
    proxy_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(proxy_socket, (struct sockaddr *)&proxy_addr, sizeof(proxy_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(proxy_socket, 5) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    while (1) {
        if ((client_socket = accept(proxy_socket, (struct sockaddr *)&client_addr, &addrlen)) == -1) {
            printf("Error accepting connection\n");
            exit(1);
        }

        printf("Connection accepted from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
            printf("Error creating socket\n");
            exit(1);
        }

        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(PROXY_PORT);
        server_addr.sin_addr.s_addr = inet_addr(argv[1]);

        if (connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
            printf("Error connecting to server\n");
            exit(1);
        }

        printf("Connection established with server %s:%d\n", inet_ntoa(server_addr.sin_addr), ntohs(server_addr.sin_port));

        while (1) {
            memset(buffer, 0, MAX_LINE);

            if ((recv(client_socket, buffer, MAX_LINE, 0)) <= 0) {
                printf("Error receiving data from client\n");
                exit(1);
            }

            if (send(server_socket, buffer, strlen(buffer), 0) == -1) {
                printf("Error sending data to server\n");
                exit(1);
            }

            if ((recv(server_socket, buffer, MAX_LINE, 0)) <= 0) {
                printf("Error receiving data from server\n");
                exit(1);
            }

            if (send(client_socket, buffer, strlen(buffer), 0) == -1) {
                printf("Error sending data to client\n");
                exit(1);
            }
        }

        close(client_socket);
        close(server_socket);
    }

    return 0;
}