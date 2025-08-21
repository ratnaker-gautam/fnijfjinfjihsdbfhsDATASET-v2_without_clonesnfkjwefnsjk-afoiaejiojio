//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <ctype.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int server_socket, client_socket[MAX_CLIENTS], max_socket, addrlen;
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    char buffer[BUFFER_SIZE];
    int opt = 1;

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Socket creation failed\n");
        exit(EXIT_FAILURE);
    }

    // Set options on the socket
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        printf("setsockopt() failed\n");
        exit(EXIT_FAILURE);
    }

    // Fill in server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind the socket to an address and port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Bind failed\n");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        printf("Listen failed\n");
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port 8080\n");

    while (1) {
        // Accept a new connection
        if ((max_socket = accept(server_socket, (struct sockaddr *)&client_addr[0], &addrlen)) < 0) {
            printf("Accept failed\n");
            exit(EXIT_FAILURE);
        }

        // Add the new socket to the list of clients
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (client_socket[i] == 0) {
                client_socket[i] = max_socket;
                break;
            }
        }
    }

    // Receive data from a client
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (client_socket[i] > 0) {
            memset(buffer, 0, BUFFER_SIZE);
            if (recv(client_socket[i], buffer, BUFFER_SIZE, 0) > 0) {
                printf("Received message from client %d: %s\n", i, buffer);
            }
        }
    }

    // Send data to a client
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (client_socket[i] > 0) {
            printf("Enter message to send to client %d:\n", i);
            fgets(buffer, BUFFER_SIZE, stdin);
            send(client_socket[i], buffer, strlen(buffer), 0);
        }
    }

    return 0;
}