//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define MAX_DATA_SIZE 1024

int main(int argc, char *argv[]) {
    int server_socket;
    int client_sockets[MAX_CLIENTS];
    int max_socket;
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;
    socklen_t client_addr_size;
    char data[MAX_DATA_SIZE];
    int data_size;
    int i;

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    // Bind socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen on socket
    if (listen(server_socket, MAX_CLIENTS) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Server started on port %d\n", PORT);

    max_socket = server_socket;
    for (i = 0; i < MAX_CLIENTS; i++) {
        client_sockets[i] = -1;
    }

    while (1) {
        // Accept new client
        if ((client_sockets[0] = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_size)) == -1) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        // Find free socket
        for (i = 1; i < MAX_CLIENTS; i++) {
            if (client_sockets[i] == -1) {
                client_sockets[i] = client_sockets[0];
                client_sockets[0] = -1;
                break;
            }
        }

        if (i == MAX_CLIENTS) {
            fprintf(stderr, "Maximum number of clients reached\n");
            close(client_sockets[0]);
        }
    }

    // Close sockets
    for (i = 0; i < MAX_CLIENTS; i++) {
        if (client_sockets[i]!= -1) {
            close(client_sockets[i]);
        }
    }

    return 0;
}