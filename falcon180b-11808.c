//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_CLIENTS 5
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int server_socket, client_socket[MAX_CLIENTS], max_client_socket;
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    char *message = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nConnection: close\r\n\r\n<html><body><h1>Hello, World!</h1></body></html>";
    char buffer[BUFFER_SIZE];

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set up server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    // Bind server address
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    // Listen for connections
    if (listen(server_socket, MAX_CLIENTS) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Server started on port 8080\n");

    while (1) {
        // Accept incoming connections
        max_client_socket = 0;
        for (int i = 0; i < MAX_CLIENTS; i++) {
            memset(&client_addr[i], 0, sizeof(client_addr[i]));
            socklen_t addr_size = sizeof(client_addr[i]);
            client_socket[i] = accept(server_socket, (struct sockaddr *)&client_addr[i], &addr_size);
            if (client_socket[i]!= -1) {
                max_client_socket = i + 1;
                break;
            }
        }

        // Send response to client
        if (max_client_socket > 0) {
            send(client_socket[0], message, strlen(message), 0);
            close(client_socket[0]);
        }
    }

    return 0;
}