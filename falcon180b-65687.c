//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netinet/in.h>

#define BUFFER_SIZE 1024
#define MAX_CLIENTS 10
#define PORT 8080

int main(int argc, char *argv[]) {
    int server_socket, client_socket[MAX_CLIENTS], client_socket_count = 0;
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    char buffer[BUFFER_SIZE];
    int addrlen = sizeof(struct sockaddr_in);

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Failed to create socket\n");
        exit(EXIT_FAILURE);
    }

    // Set server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind socket to address
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(struct sockaddr_in)) < 0) {
        printf("Failed to bind socket\n");
        exit(EXIT_FAILURE);
    }

    // Listen on socket
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        printf("Failed to listen on socket\n");
        exit(EXIT_FAILURE);
    }

    printf("QoS Monitor Server started on port %d\n", PORT);

    while (1) {
        // Accept incoming connections
        if (client_socket_count >= MAX_CLIENTS) {
            printf("Maximum number of clients reached\n");
            continue;
        }

        if ((client_socket[client_socket_count] = accept(server_socket, (struct sockaddr *)&client_addr[client_socket_count], (socklen_t*)&addrlen)) < 0) {
            printf("Failed to accept connection\n");
            continue;
        }

        printf("Client connected with IP address: %s and port: %d\n", inet_ntoa(client_addr[client_socket_count].sin_addr), ntohs(client_addr[client_socket_count].sin_port));
        client_socket_count++;
    }

    return 0;
}