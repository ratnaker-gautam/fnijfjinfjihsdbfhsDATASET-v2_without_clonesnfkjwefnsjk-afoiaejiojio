//Falcon-180B DATASET v1.0 Category: Hotel Management System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <arpa/inet.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main(int argc, char **argv) {
    int server_socket = socket(AF_UNIX, SOCK_STREAM, 0);
    struct sockaddr_un server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sun_family = AF_UNIX;
    strcpy(server_addr.sun_path, "/tmp/server.sock");
    unlink(server_addr.sun_path);
    bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(server_socket, MAX_CLIENTS);

    int client_sockets[MAX_CLIENTS];
    int num_clients = 0;
    char client_names[MAX_CLIENTS][50];

    while (1) {
        printf("Waiting for client connection...\n");
        socklen_t client_size = sizeof(struct sockaddr_un);
        int client_socket = accept(server_socket, (struct sockaddr *)&client_sockets[num_clients], &client_size);
        if (client_socket == -1) {
            printf("Error accepting client connection\n");
            continue;
        }
        num_clients++;
        printf("Client connected: %s\n", client_names[num_clients-1]);

        char buffer[BUFFER_SIZE];
        while (1) {
            memset(buffer, 0, BUFFER_SIZE);
            int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
            if (bytes_received <= 0) {
                printf("Client disconnected: %s\n", client_names[num_clients-1]);
                close(client_socket);
                num_clients--;
                break;
            }
            printf("Message from %s: %s\n", client_names[num_clients-1], buffer);
        }
    }

    return 0;
}