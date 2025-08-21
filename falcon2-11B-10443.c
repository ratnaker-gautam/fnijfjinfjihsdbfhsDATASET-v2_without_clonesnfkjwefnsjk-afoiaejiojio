//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <string.h>

#define BACKLOG 5

void start_server(int port) {
    int server_fd, new_socket_fd;
    struct sockaddr_in server_addr, client_addr;
    int addrlen = sizeof(client_addr);
    char buffer[1024];

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("Error on binding");
        exit(EXIT_FAILURE);
    }

    listen(server_fd, BACKLOG);

    while (1) {
        new_socket_fd = accept(server_fd, (struct sockaddr *)&client_addr, &addrlen);
        if (new_socket_fd == -1) {
            perror("Error on accept");
            continue;
        }

        printf("New connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
        printf("Accepting client request...\n");

        int len = recv(new_socket_fd, buffer, sizeof(buffer), 0);
        if (len == -1) {
            perror("Error receiving request");
            close(new_socket_fd);
            continue;
        }

        printf("Received %d bytes from client\n", len);

        send(new_socket_fd, "HTTP/1.1 200 OK\r\n\r\n", 28, 0);

        close(new_socket_fd);
        printf("Closing connection to client\n");
    }

    close(server_fd);
    printf("Server stopped\n");
    exit(EXIT_SUCCESS);
}

int main() {
    int port = 80;
    start_server(port);
    return 0;
}