//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <errno.h>

int main(int argc, char *argv[]) {
    int server_socket;
    struct sockaddr_in server_address;
    int port = 8080;
    int opt = 1;
    int optval = 1;
    char buffer[1024] = {0};

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        return 1;
    }

    bzero(&server_address, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(port);

    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        perror("bind");
        return 1;
    }

    if (listen(server_socket, 5) == -1) {
        perror("listen");
        return 1;
    }

    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval)) == -1) {
        perror("setsockopt");
        return 1;
    }

    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEPORT, &optval, sizeof(optval)) == -1) {
        perror("setsockopt");
        return 1;
    }

    printf("Server running...\n");

    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);

        if (client_socket == -1) {
            perror("accept");
            continue;
        }

        char *http_request = NULL;
        int request_length = 0;
        int response_length = 0;

        if ((http_request = malloc(sizeof(char) * 1024)) == NULL) {
            perror("malloc");
            close(client_socket);
            continue;
        }

        if ((request_length = recv(client_socket, http_request, sizeof(char) * 1024, 0)) == -1) {
            perror("recv");
            free(http_request);
            close(client_socket);
            continue;
        }

        if ((response_length = send(client_socket, "HTTP/1.1 200 OK\r\nContent-Length: 0\r\n\r\n", sizeof(char) * 64, 0)) == -1) {
            perror("send");
            free(http_request);
            close(client_socket);
            continue;
        }

        free(http_request);
        close(client_socket);
    }

    return 0;
}