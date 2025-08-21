//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <signal.h>
#include <errno.h>

#define SERVER_PORT 8080
#define CLIENT_PORT 8081
#define SERVER_ADDR "127.0.0.1"

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int addrlen = sizeof(struct sockaddr_in);
    char buffer[1024];
    int read, write;

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Error opening socket");
        exit(1);
    }

    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(struct sockaddr_in)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    if (listen(server_socket, 5) < 0) {
        perror("Error listening on socket");
        exit(1);
    }

    printf("Server listening on port %d...\n", SERVER_PORT);

    while (1) {
        if ((client_socket = accept(server_socket, (struct sockaddr*)&client_addr, (socklen_t*)&addrlen)) < 0) {
            perror("Error accepting client connection");
            exit(1);
        }

        printf("Client connected: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        if ((read = recv(client_socket, buffer, sizeof(buffer), 0)) < 0) {
            perror("Error reading from client");
            exit(1);
        }

        if ((write = send(server_socket, buffer, read, 0)) < 0) {
            perror("Error writing to server");
            exit(1);
        }

        if (write!= read) {
            perror("Error writing to server");
            exit(1);
        }

        close(client_socket);
    }

    close(server_socket);
    return 0;
}