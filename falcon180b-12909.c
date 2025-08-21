//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 10
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_size;
    char buffer[BUFFER_SIZE];

    // create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        error("socket");
    }

    // set server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // bind server address
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        error("bind");
    }

    // listen on socket
    if (listen(server_socket, BACKLOG) == -1) {
        error("listen");
    }

    while (1) {
        // accept client connection
        client_addr_size = sizeof(client_addr);
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_size)) == -1) {
            error("accept");
        }

        // receive data from client
        memset(buffer, 0, BUFFER_SIZE);
        if (recv(client_socket, buffer, BUFFER_SIZE, 0) == -1) {
            error("recv");
        }
        printf("Received data: %s\n", buffer);

        // send data to client
        strcpy(buffer, "ACK");
        if (send(client_socket, buffer, strlen(buffer), 0) == -1) {
            error("send");
        }

        // close client connection
        close(client_socket);
    }

    return 0;
}