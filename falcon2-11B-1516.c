//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <string.h>

#define MAX_CONNECTIONS 5
#define BUFFER_SIZE 1024

int main() {
    int listen_socket, client_socket, port_number, n;
    struct sockaddr_in server_addr, client_addr;
    int addr_size;
    char buffer[BUFFER_SIZE];

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket == -1) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(5000);

    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    if (listen(listen_socket, MAX_CONNECTIONS) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    port_number = htons(5000);
    addr_size = sizeof(client_addr);

    while (1) {
        client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, (socklen_t*)&addr_size);
        if (client_socket < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        printf("New connection from %s\n", inet_ntoa(client_addr.sin_addr));

        while ((n = recv(client_socket, buffer, BUFFER_SIZE, 0)) > 0) {
            printf("%s", buffer);
            send(client_socket, buffer, n, 0);
        }

        close(client_socket);
    }

    close(listen_socket);
    return 0;
}