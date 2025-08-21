//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENTS 10
#define MAX_DATA_SIZE 1024

int main(int argc, char *argv[]) {
    int server_socket, client_socket[MAX_CLIENTS];
    int opt = 1;
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    int addrlen = sizeof(client_addr[0]);
    char buffer[MAX_DATA_SIZE];

    for (int i = 0; i < MAX_CLIENTS; i++) {
        client_socket[i] = -1;
    }

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(server_socket, MAX_CLIENTS) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    while (1) {
        printf("Waiting for client to connect...\n");
        int new_socket = accept(server_socket, (struct sockaddr *)&client_addr[0], (socklen_t*)&addrlen);
        if (new_socket == -1) {
            printf("Error accepting connection\n");
            exit(1);
        }

        int i;
        for (i = 0; i < MAX_CLIENTS; i++) {
            if (client_socket[i] == -1) {
                client_socket[i] = new_socket;
                printf("Client %d connected\n", i+1);
                break;
            }
        }

        if (i == MAX_CLIENTS) {
            printf("Maximum clients reached\n");
            close(new_socket);
        }
    }

    return 0;
}