//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int server_socket, client_socket[MAX_CLIENTS];
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    int addrlen = sizeof(client_addr[0]);
    char buffer[BUFFER_SIZE];
    int bytes_received;
    int i;

    memset(client_addr, 0, sizeof(client_addr));
    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (server_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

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

    printf("Server is listening on port 8080\n");

    while (1) {
        for (i = 0; i < MAX_CLIENTS; i++) {
            if (client_socket[i] == 0) {
                if ((client_socket[i] = accept(server_socket, (struct sockaddr *)&client_addr[i], (socklen_t*)&addrlen)) == -1) {
                    printf("Error accepting connection\n");
                    exit(1);
                }
                printf("Client %d connected\n", i + 1);
            }
        }

        for (i = 0; i < MAX_CLIENTS; i++) {
            if (client_socket[i]!= 0) {
                bytes_received = recv(client_socket[i], buffer, BUFFER_SIZE, 0);

                if (bytes_received == 0) {
                    printf("Client %d disconnected\n", i + 1);
                    close(client_socket[i]);
                    client_socket[i] = 0;
                } else {
                    printf("Client %d sent: %s\n", i + 1, buffer);
                    send(client_socket[i], buffer, bytes_received, 0);
                }
            }
        }
    }

    return 0;
}