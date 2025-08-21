//Falcon-180B DATASET v1.0 Category: Networking ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 10
#define BUFFER_SIZE 1024

void error_handling(char *message);

int main(int argc, char **argv) {
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    int addrlen;
    int new_socket;
    char *message = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: 30\r\n\r\n<h1>Hello, World!</h1>";

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_socket == -1) {
        error_handling("socket failed");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        error_handling("bind failed");
    }

    if (listen(listen_socket, BACKLOG) == -1) {
        error_handling("listen failed");
    }

    while (1) {
        addrlen = sizeof(client_addr);
        new_socket = accept(listen_socket, (struct sockaddr *)&client_addr, &addrlen);

        if (new_socket == -1) {
            error_handling("accept failed");
        }

        send(new_socket, message, strlen(message), 0);
        close(new_socket);
    }

    return 0;
}

void error_handling(char *message) {
    perror(message);
    exit(1);
}