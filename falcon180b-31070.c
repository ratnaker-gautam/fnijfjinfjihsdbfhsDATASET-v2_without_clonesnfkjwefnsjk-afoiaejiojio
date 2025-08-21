//Falcon-180B DATASET v1.0 Category: Chat server ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define TRUE 1
#define FALSE 0
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main(int argc, char **argv) {
    int server_socket, new_socket;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    int addrlen;
    int opt = TRUE;
    int client_socket[MAX_CLIENTS];
    int max_clients = 0;
    int i;

    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (server_socket == 0) {
        printf("Could not create socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(12345);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Bind failed\n");
        exit(1);
    }

    if (listen(server_socket, 5) < 0) {
        printf("Listen failed\n");
        exit(1);
    }

    printf("Server is running on port 12345\n");

    while (opt) {
        addrlen = sizeof(client_addr);
        new_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addrlen);

        if (new_socket < 0) {
            printf("Accept failed\n");
            exit(1);
        }

        if (max_clients == MAX_CLIENTS) {
            send(new_socket, "Server is full\n", 14, 0);
            close(new_socket);
            continue;
        }

        for (i = 0; i < max_clients; i++) {
            if (client_socket[i] == 0) {
                client_socket[i] = new_socket;
                max_clients++;
                break;
            }
        }

        if (i == max_clients) {
            send(new_socket, "Server is full\n", 14, 0);
            close(new_socket);
        } else {
            printf("New connection: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
        }
    }

    close(server_socket);
    return 0;
}