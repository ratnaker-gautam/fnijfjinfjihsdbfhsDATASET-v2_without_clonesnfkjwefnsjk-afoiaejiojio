//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SERVER_PORT 8080
#define SERVER_ADDR "127.0.0.1"
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int client_socket, server_socket;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    socklen_t client_size;
    int opt = 1;

    // create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    // set options
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        printf("Error setting socket options\n");
        exit(1);
    }

    // bind socket
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(SERVER_ADDR);
    server_addr.sin_port = htons(SERVER_PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error binding socket\n");
        exit(1);
    }

    // listen for connections
    if (listen(server_socket, 10) < 0) {
        printf("Error listening on socket\n");
        exit(1);
    }

    while (1) {
        // accept connection
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_size)) < 0) {
            printf("Error accepting connection\n");
            exit(1);
        }

        printf("Connection accepted\n");

        // send welcome message
        send(client_socket, "Welcome to the server!\n", strlen("Welcome to the server!\n"), 0);

        // receive message from client
        memset(buffer, 0, BUFFER_SIZE);
        if (recv(client_socket, buffer, BUFFER_SIZE, 0) < 0) {
            printf("Error receiving message\n");
            exit(1);
        }

        printf("Client message: %s\n", buffer);

        // send response to client
        sprintf(buffer, "Server response: %s\n", buffer);
        send(client_socket, buffer, strlen(buffer), 0);

        // close connection
        close(client_socket);
    }

    return 0;
}