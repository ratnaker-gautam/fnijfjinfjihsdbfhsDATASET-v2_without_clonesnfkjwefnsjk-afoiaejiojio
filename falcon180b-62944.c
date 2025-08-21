//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define TRUE  1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10

int main(int argc, char *argv[]) {

    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int opt = TRUE;
    int addrlen = sizeof(client_addr);

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_socket == -1) {
        printf("Error: Unable to create socket.\n");
        exit(1);
    }

    if (setsockopt(listen_socket, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt))) {
        printf("Error: Unable to set socket option.\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    if (bind(listen_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error: Unable to bind socket.\n");
        exit(1);
    }

    if (listen(listen_socket, BACKLOG) == -1) {
        printf("Error: Unable to listen on socket.\n");
        exit(1);
    }

    while(TRUE) {
        printf("Waiting for connection...\n");
        client_socket = accept(listen_socket, (struct sockaddr*)&client_addr, (socklen_t*)&addrlen);

        if (client_socket == -1) {
            printf("Error: Unable to accept connection.\n");
            exit(1);
        }

        printf("Connection accepted from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        char buffer[1024];
        memset(buffer, 0, sizeof(buffer));

        send(client_socket, "Welcome to the server!\n", strlen("Welcome to the server!\n"), 0);

        while (recv(client_socket, buffer, sizeof(buffer), 0) > 0) {
            printf("Received message: %s\n", buffer);
        }

        close(client_socket);
    }

    close(listen_socket);
    return 0;
}