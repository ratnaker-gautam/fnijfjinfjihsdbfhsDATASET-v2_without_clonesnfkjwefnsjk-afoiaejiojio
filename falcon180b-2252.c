//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define SERVER_PORT 8080
#define SERVER_ADDR "127.0.0.1"
#define SERVER_BACKLOG 10

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main() {
    int server_socket;
    struct sockaddr_in server_addr;
    int client_socket[MAX_CLIENTS];
    int max_clients = 0;
    int opt = 1;
    char buffer[BUFFER_SIZE];
    char client_ip[INET_ADDRSTRLEN];
    int client_port;
    int addrlen = sizeof(struct sockaddr_in);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set options
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    // Bind socket
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(SERVER_PORT);
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen on socket
    if (listen(server_socket, SERVER_BACKLOG) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Sherlock Holmes' TCP/IP Server started on port %d\n", SERVER_PORT);

    while (1) {
        // Accept connections
        int new_socket = accept(server_socket, (struct sockaddr *)&server_addr, &addrlen);
        if (new_socket == -1) {
            perror("accept");
            continue;
        }

        inet_ntop(AF_INET, &server_addr.sin_addr, client_ip, INET_ADDRSTRLEN);
        printf("Client connected: %s:%d\n", client_ip, ntohs(server_addr.sin_port));

        // Add client to list
        for (int i = 0; i < max_clients; i++) {
            if (client_socket[i] == -1) {
                client_socket[i] = new_socket;
                max_clients++;
                break;
            }
        }
    }

    return 0;
}