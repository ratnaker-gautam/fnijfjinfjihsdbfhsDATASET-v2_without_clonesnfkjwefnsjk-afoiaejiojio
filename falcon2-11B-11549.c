//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

void handle_client(int client_socket) {
    char buffer[1024];
    bzero(buffer, 1024);
    int bytes_read = recv(client_socket, buffer, 1024, 0);
    if (bytes_read <= 0) {
        perror("recv");
        close(client_socket);
        return;
    }
    printf("Received: %s\n", buffer);
    send(client_socket, "Hello, world!", 12, 0);
    close(client_socket);
}

int main(int argc, char *argv[]) {
    int server_socket, client_socket, bytes_read;
    struct sockaddr_in server_address, client_address;
    int addrlen = sizeof(struct sockaddr_in);

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(1);
    }

    bzero((char *) &server_address, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *) &server_address, sizeof(server_address)) < 0) {
        perror("bind");
        exit(1);
    }

    if (listen(server_socket, 5) < 0) {
        perror("listen");
        exit(1);
    }

    while (1) {
        printf("Waiting for a connection...\n");
        if ((client_socket = accept(server_socket, (struct sockaddr *) &client_address, (socklen_t *) &addrlen)) < 0) {
            perror("accept");
            exit(1);
        }
        handle_client(client_socket);
    }

    return 0;
}