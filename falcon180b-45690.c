//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define PORT 8080
#define MAX_REQUEST_LENGTH 1024
#define MAX_RESPONSE_LENGTH 8192

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    if (listen(server_socket, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d\n", PORT);

    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket == -1) {
            perror("accept");
            continue;
        }

        char request[MAX_REQUEST_LENGTH];
        memset(request, 0, sizeof(request));
        int request_length = recv(client_socket, request, MAX_REQUEST_LENGTH, 0);
        if (request_length <= 0) {
            close(client_socket);
            continue;
        }

        char response[MAX_RESPONSE_LENGTH];
        memset(response, 0, sizeof(response));
        int response_length = sprintf(response, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: %d\r\n\r\n", strlen("<h1>Hello World!</h1>"));
        response_length += strlen("<h1>Hello World!</h1>");

        send(client_socket, response, response_length, 0);
        close(client_socket);
    }

    close(server_socket);
    return 0;
}