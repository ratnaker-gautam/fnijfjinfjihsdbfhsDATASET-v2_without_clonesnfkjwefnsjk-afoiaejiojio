//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_CLIENTS 10
#define PORT 8080
#define BACKLOG 5

int main(int argc, char *argv[]) {
    int server_socket, new_socket, valread, sd;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    char buffer[1024];

    int i = 0;
    int client_socket[MAX_CLIENTS];

    for (i = 0; i < MAX_CLIENTS; i++) {
        client_socket[i] = -1;
    }

    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (server_socket == -1) {
        printf("socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        printf("setsockopt");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&address, sizeof(address)) < 0) {
        printf("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_socket, BACKLOG) < 0) {
        printf("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        printf("\nWaiting for connections...\n");

        memset(&address, 0, sizeof(address));
        addrlen = sizeof(address);

        new_socket = accept(server_socket, (struct sockaddr *)&address, (socklen_t*)&addrlen);

        if (new_socket == -1) {
            printf("accept");
            exit(EXIT_FAILURE);
        }

        for (i = 0; i < MAX_CLIENTS; i++) {
            if (client_socket[i] == -1) {
                client_socket[i] = new_socket;
                printf("\nConnection with client %d established\n", i + 1);
                break;
            }
        }
    }

    close(server_socket);

    return 0;
}