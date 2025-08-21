//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>

#define MAX_DATA_SIZE 1024
#define SERVER_PORT 8080
#define MAX_CLIENTS 10

int main(int argc, char *argv[]) {
    int server_socket = 0;
    int client_socket[MAX_CLIENTS] = { 0 };
    int max_socket = 0;
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr[MAX_CLIENTS];
    char buffer[MAX_DATA_SIZE];
    int opt = 1;
    int addrlen = sizeof(struct sockaddr_in);
    int i, j, bytes_received;
    fd_set master_fds, read_fds;

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        printf("Error setting socket option\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(server_socket, MAX_CLIENTS) < 0) {
        printf("Error listening on socket\n");
        exit(1);
    }

    FD_ZERO(&master_fds);
    FD_ZERO(&read_fds);

    FD_SET(server_socket, &master_fds);
    max_socket = server_socket;

    for (i = 0; i < MAX_CLIENTS; i++) {
        client_socket[i] = 0;
    }

    while (1) {
        read_fds = master_fds;
        if (select(max_socket + 1, &read_fds, NULL, NULL, NULL) < 0) {
            printf("Error with select()\n");
            exit(1);
        }

        for (i = 0; i <= max_socket; i++) {
            if (FD_ISSET(i, &read_fds)) {
                if (i == server_socket) {
                    if ((client_socket[j] = accept(server_socket, (struct sockaddr *)&client_addr[j], (socklen_t*)&addrlen)) < 0) {
                        printf("Error accepting connection\n");
                        exit(1);
                    }
                    printf("Client %d connected\n", j+1);
                    FD_SET(client_socket[j], &master_fds);
                    max_socket = client_socket[j];
                    j++;
                } else {
                    bytes_received = recv(i, buffer, MAX_DATA_SIZE, 0);
                    if (bytes_received <= 0) {
                        close(i);
                        FD_CLR(i, &master_fds);
                        printf("Client %d disconnected\n", i-SERVER_PORT+1);
                    } else {
                        send(i, buffer, bytes_received, 0);
                    }
                }
            }
        }
    }

    return 0;
}