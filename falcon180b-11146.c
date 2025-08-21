//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: random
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
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int master_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int opt = 1;
    int addrlen = sizeof(client_addr);
    char buffer[BUFFER_SIZE];
    int client_count = 0;

    master_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (master_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    setsockopt(master_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(master_socket, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(master_socket, MAX_CLIENTS);

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        client_socket = accept(master_socket, (struct sockaddr *)&client_addr, &addrlen);
        if (client_socket == -1) {
            printf("Error accepting connection\n");
            continue;
        }
        client_count++;
        printf("Client %d connected\n", client_count);

        while (1) {
            memset(buffer, 0, BUFFER_SIZE);
            int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
            if (bytes_received <= 0) {
                printf("Client %d disconnected\n", client_count);
                close(client_socket);
                break;
            }
            printf("Client %d sent: %s\n", client_count, buffer);
        }
    }

    close(master_socket);
    return 0;
}