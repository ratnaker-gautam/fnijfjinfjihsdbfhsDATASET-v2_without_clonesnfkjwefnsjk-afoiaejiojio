//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define TRUE 1
#define FALSE 0
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

struct client {
    int socket;
    char hostname[256];
    char ip[16];
    int port;
    int is_connected;
};

int main(int argc, char *argv[]) {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int addrlen, opt = TRUE;
    char buffer[BUFFER_SIZE];
    int bytes_received;
    struct client clients[MAX_CLIENTS];
    int num_clients = 0;
    int i;

    memset(clients, 0, sizeof(clients));

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(12345);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(server_socket, MAX_CLIENTS) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Server started on port %d\n", ntohs(server_addr.sin_port));

    while (TRUE) {
        bytes_received = recvfrom(server_socket, buffer, BUFFER_SIZE, 0, (struct sockaddr *)&client_addr, &addrlen);
        if (bytes_received <= 0) {
            continue;
        }

        for (i = 0; i < num_clients; i++) {
            if (clients[i].is_connected && clients[i].socket!= client_socket) {
                send(clients[i].socket, buffer, bytes_received, 0);
            }
        }
    }

    close(server_socket);

    return 0;
}