//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main() {
    int master_socket, client_socket[MAX_CLIENTS], client_length, new_socket, max_socket;
    int opt = 1;
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    char buffer[BUFFER_SIZE];

    master_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (master_socket == 0) {
        printf("Error creating master socket\n");
        exit(1);
    }

    setsockopt(master_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    if (bind(master_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error binding master socket\n");
        exit(1);
    }

    if (listen(master_socket, MAX_CLIENTS) < 0) {
        printf("Error listening on master socket\n");
        exit(1);
    }

    printf("Server listening on port %d\n", PORT);

    while (1) {
        socklen_t addr_size = sizeof(struct sockaddr_in);
        new_socket = accept(master_socket, (struct sockaddr *)&client_addr[0], &addr_size);

        if (new_socket < 0) {
            printf("Error accepting new connection\n");
            continue;
        }

        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (client_socket[i] == 0) {
                client_socket[i] = new_socket;
                max_socket = i;
                break;
            }
        }

        if (max_socket == 0) {
            printf("Maximum number of clients reached\n");
            close(new_socket);
            continue;
        }

        printf("New client connected on socket %d\n", new_socket);
    }

    return 0;
}