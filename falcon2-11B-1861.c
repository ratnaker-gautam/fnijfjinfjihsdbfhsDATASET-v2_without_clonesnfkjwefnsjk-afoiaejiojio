//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <string.h>
#include <arpa/inet.h>

#define MAX_CONNECTIONS 5

int main() {
    int server_socket, port_number, client_socket, n;
    struct sockaddr_in server_address, client_address;
    char buffer[1024];

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(5000); // Example port number
    server_address.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_socket, (struct sockaddr*)&server_address, sizeof(server_address)) == -1) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_socket, MAX_CONNECTIONS) == -1) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    for (;;) {
        if ((client_socket = accept(server_socket, (struct sockaddr*)&client_address, (socklen_t*)&n)) == -1) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        printf("Accepted connection from %s:%d\n", inet_ntoa(client_address.sin_addr), ntohs(client_address.sin_port));

        while ((n = recv(client_socket, buffer, sizeof(buffer), 0)) > 0) {
            printf("Received data from %s:%d: %s\n", inet_ntoa(client_address.sin_addr), ntohs(client_address.sin_port), buffer);
            send(client_socket, buffer, n, 0);
        }

        close(client_socket);
    }

    close(server_socket);
    return 0;
}