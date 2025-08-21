//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int server_socket;
    int client_socket[MAX_CLIENTS];
    int max_socket;
    int opt = 1;
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr[MAX_CLIENTS];
    char buffer[BUFFER_SIZE];

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set options on socket
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        printf("Error setting options on socket\n");
        exit(1);
    }

    // Set server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(12345);

    // Bind socket to address
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error binding socket to address\n");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        printf("Error listening for incoming connections\n");
        exit(1);
    }

    // Accept incoming connections
    while (1) {
        max_socket = 0;
        for (int i = 0; i < MAX_CLIENTS; i++) {
            socklen_t addrlen = sizeof(client_addr[i]);
            if ((client_socket[i] = accept(server_socket, (struct sockaddr *)&client_addr[i], &addrlen))!= 0) {
                printf("Client %d connected\n", i);
                max_socket = i;
            }
        }

        // Send welcome message to client
        if (max_socket!= 0) {
            sprintf(buffer, "Welcome to the server, client %d!\n", max_socket);
            send(client_socket[max_socket], buffer, strlen(buffer), 0);
        }

        // Receive data from client
        if (max_socket!= 0) {
            memset(buffer, 0, BUFFER_SIZE);
            int bytes_received = recv(client_socket[max_socket], buffer, BUFFER_SIZE, 0);
            if (bytes_received > 0) {
                printf("Client %d sent: %s\n", max_socket, buffer);
            }
        }

        // Close socket if client disconnects
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (client_socket[i]!= 0) {
                if (shutdown(client_socket[i], SHUT_RDWR) < 0) {
                    printf("Error shutting down socket\n");
                }
                close(client_socket[i]);
                client_socket[i] = 0;
            }
        }
    }

    return 0;
}