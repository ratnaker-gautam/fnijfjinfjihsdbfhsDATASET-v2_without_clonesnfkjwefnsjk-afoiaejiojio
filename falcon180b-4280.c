//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFFER_SIZE 1024
#define SERVER_PORT 8080
#define SERVER_ADDR "127.0.0.1"

int main(int argc, char *argv[]) {
    int client_socket, server_socket;
    struct sockaddr_in client_addr, server_addr;
    char buffer[BUFFER_SIZE];
    int addrlen = sizeof(client_addr);
    int server_len = sizeof(server_addr);

    printf("Starting HTTP proxy on port %d\n", SERVER_PORT);

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_ADDR, &server_addr.sin_addr);

    if (connect(server_socket, (struct sockaddr *)&server_addr, server_len) == -1) {
        printf("Error connecting to server\n");
        close(server_socket);
        exit(1);
    }

    while (1) {
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addrlen)) == -1) {
            printf("Error accepting connection\n");
            close(server_socket);
            exit(1);
        }

        while (1) {
            memset(buffer, 0, BUFFER_SIZE);

            if (recv(client_socket, buffer, BUFFER_SIZE, 0) == 0) {
                printf("Client disconnected\n");
                close(client_socket);
                break;
            }

            if (send(server_socket, buffer, strlen(buffer), 0) == -1) {
                printf("Error sending data to server\n");
                close(client_socket);
                close(server_socket);
                exit(1);
            }

            if (recv(server_socket, buffer, BUFFER_SIZE, 0) == 0) {
                printf("Server disconnected\n");
                close(server_socket);
                close(client_socket);
                break;
            }

            if (send(client_socket, buffer, strlen(buffer), 0) == -1) {
                printf("Error sending data to client\n");
                close(client_socket);
                close(server_socket);
                exit(1);
            }
        }
    }

    close(server_socket);
    return 0;
}