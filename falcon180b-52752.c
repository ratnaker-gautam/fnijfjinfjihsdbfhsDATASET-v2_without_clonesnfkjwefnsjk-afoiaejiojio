//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int server_socket, client_socket[MAX_CLIENTS];
    struct sockaddr_in server_address;
    struct sockaddr_in client_address[MAX_CLIENTS];
    int client_size[MAX_CLIENTS];
    char buffer[BUFFER_SIZE];
    int index = 0;
    int max_index = 0;
    int opt = 1;

    // Create server socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Failed to create server socket\n");
        exit(1);
    }

    // Set server socket options
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        printf("Failed to set socket option\n");
        exit(1);
    }

    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &server_address.sin_addr);

    // Bind server socket
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        printf("Failed to bind server socket\n");
        exit(1);
    }

    // Listen on server socket
    if (listen(server_socket, 3) == -1) {
        printf("Failed to listen on server socket\n");
        exit(1);
    }

    while (1) {
        // Accept client connection
        socklen_t client_size_temp = sizeof(client_address[index]);
        if ((client_socket[index] = accept(server_socket, (struct sockaddr *)&client_address[index], &client_size_temp)) == -1) {
            printf("Failed to accept client connection\n");
            exit(1);
        }

        client_size[index] = client_size_temp;
        printf("Client %d connected\n", index + 1);

        if (index == MAX_CLIENTS - 1) {
            printf("Maximum number of clients reached\n");
            exit(1);
        }

        index++;
    }

    return 0;
}