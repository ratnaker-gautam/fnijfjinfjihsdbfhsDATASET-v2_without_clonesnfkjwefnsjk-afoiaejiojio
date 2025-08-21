//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int server_socket;
    int client_socket[MAX_CLIENTS];
    int max_socket;
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr[MAX_CLIENTS];
    char buffer[BUFFER_SIZE];
    int opt = TRUE;
    int addrlen;
    int new_socket;
    int i;

    printf("Server Started\n");

    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (server_socket == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_socket, BACKLOG) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    while (TRUE) {
        addrlen = sizeof(client_addr[0]);
        new_socket = accept(server_socket, (struct sockaddr *)&client_addr[0], &addrlen);

        if (new_socket == -1) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        if (max_socket == 0) {
            client_socket[0] = new_socket;
            max_socket = 1;
        } else {
            for (i = 0; i < MAX_CLIENTS; i++) {
                if (client_socket[i] == 0) {
                    client_socket[i] = new_socket;
                    break;
                }
            }

            if (i == MAX_CLIENTS) {
                close(new_socket);
                printf("Server is full\n");
            }
        }
    }

    return 0;
}