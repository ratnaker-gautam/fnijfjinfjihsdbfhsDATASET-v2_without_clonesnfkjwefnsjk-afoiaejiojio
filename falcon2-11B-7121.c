//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    // Create the server socket
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        printf("Failed to create server socket\n");
        exit(1);
    }

    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(8080);
    server_address.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        printf("Failed to bind server socket\n");
        exit(1);
    }

    if (listen(server_socket, 5) == -1) {
        printf("Failed to listen on server socket\n");
        exit(1);
    }

    int client_socket = accept(server_socket, NULL, NULL);
    if (client_socket == -1) {
        printf("Failed to accept client connection\n");
        exit(1);
    }

    char buffer[1024];
    while (1) {
        int n = read(client_socket, buffer, sizeof(buffer));
        if (n <= 0) {
            printf("Failed to read from client socket\n");
            exit(1);
        }

        printf("%s", buffer);
        write(STDOUT_FILENO, buffer, n);

        int size = sizeof(buffer);
        write(client_socket, buffer, size);
    }

    return 0;
}