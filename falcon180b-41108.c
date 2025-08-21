//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <errno.h>

#define MAX_CLIENTS 10
#define MAX_LINE 1024

int main(int argc, char *argv[]) {
    int server_socket, client_socket[MAX_CLIENTS], max_socket, addrlen, new_socket, i;
    char buffer[MAX_LINE];
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen on socket
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port 8080\n");

    addrlen = sizeof(client_addr[0]);
    max_socket = server_socket;

    for (i = 0; i < MAX_CLIENTS; i++) {
        client_socket[i] = 0;
    }

    while (1) {
        // Accept a new connection
        new_socket = accept(server_socket, (struct sockaddr *)&client_addr[0], &addrlen);

        if (new_socket < 0) {
            perror("accept");
        } else {
            // Find an available socket
            for (i = 0; i < MAX_CLIENTS; i++) {
                if (client_socket[i] == 0) {
                    client_socket[i] = new_socket;
                    break;
                }
            }

            if (i == MAX_CLIENTS) {
                printf("No available sockets\n");
                close(new_socket);
            } else {
                printf("New connection on socket %d\n", new_socket);
            }
        }
    }

    return 0;
}