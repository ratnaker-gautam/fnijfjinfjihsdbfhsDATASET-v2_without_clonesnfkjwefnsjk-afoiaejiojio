//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define MAX_DATA_SIZE 1024

int main(int argc, char *argv[]) {
    int server_socket, client_socket[MAX_CLIENTS], max_socket, addrlen;
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    char buffer[MAX_DATA_SIZE];
    int opt = 1;
    int i, j, activity, sd;

    printf("Server started on port %d\n", PORT);

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set options on the socket
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        printf("setsockopt");
        exit(EXIT_FAILURE);
    }

    // Fill server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the server socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        printf("listen");
        exit(EXIT_FAILURE);
    }

    addrlen = sizeof(client_addr[0]);
    while (1) {
        // Accept a new connection
        if ((sd = accept(server_socket, (struct sockaddr *)&client_addr[0], &addrlen)) < 0) {
            printf("accept");
            exit(EXIT_FAILURE);
        }

        // Add socket to master set
        for (i = 0; i < MAX_CLIENTS; i++) {
            if (client_socket[i] == 0) {
                client_socket[i] = sd;
                break;
            }
        }

        // Notify all clients of new connection
        for (j = 0; j < MAX_CLIENTS; j++) {
            if (client_socket[j] > 0) {
                send(client_socket[j], "New connection\n", 15, 0);
            }
        }

        printf("New connection on socket %d\n", sd);
    }

    return 0;
}