//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_CLIENTS 10
#define MAX_REQUEST_SIZE 1024
#define PORT 8080
#define SERVER_ADDRESS "127.0.0.1"

int main(int argc, char *argv[]) {
    int server_socket, client_socket[MAX_CLIENTS];
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    int opt = 1;
    int addrlen = sizeof(client_addr[0]);
    char buffer[MAX_REQUEST_SIZE];
    int max_client = 0;

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Error creating socket.\n");
        exit(1);
    }

    // Set options on the socket
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt))) {
        printf("Error setting socket option.\n");
        exit(1);
    }

    // Bind the socket to an address and port
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(SERVER_ADDRESS);
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error binding socket.\n");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        printf("Error listening on socket.\n");
        exit(1);
    }

    printf("Server is running on port %d.\n", PORT);

    while (1) {
        // Accept a new connection
        if (max_client >= MAX_CLIENTS) {
            printf("Maximum number of clients reached.\n");
            continue;
        }

        if ((client_socket[max_client] = accept(server_socket, (struct sockaddr *)&client_addr[max_client], (socklen_t*)&addrlen)) < 0) {
            printf("Error accepting connection.\n");
            continue;
        }

        printf("New client connected: %s:%d\n", inet_ntoa(client_addr[max_client].sin_addr), ntohs(client_addr[max_client].sin_port));
        max_client++;
    }

    return 0;
}