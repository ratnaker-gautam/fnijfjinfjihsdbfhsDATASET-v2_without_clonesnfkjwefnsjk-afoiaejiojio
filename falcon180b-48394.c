//Falcon-180B DATASET v1.0 Category: Network Ping Test ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int server_socket, client_socket, client_socket_array[MAX_CLIENTS], max_clients = 0, bytes_received, i;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(9001);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind socket to address
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error binding socket\n");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Server is listening on port 9001\n");

    while (1) {
        // Accept incoming connections
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, sizeof(client_addr))) < 0) {
            printf("Error accepting connection\n");
            exit(1);
        }

        // Add client socket to array
        client_socket_array[max_clients] = client_socket;
        max_clients++;

        // Send welcome message to client
        send(client_socket, "Welcome to the server\n", strlen("Welcome to the server\n"), 0);

        // Fork a new process to handle the client
        if (fork() == 0) {
            // Child process
            close(server_socket);

            // Loop to receive and send messages
            while (1) {
                bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);

                if (bytes_received <= 0) {
                    printf("Client disconnected\n");
                    close(client_socket);
                    exit(1);
                }

                // Send message to all clients
                for (i = 0; i < max_clients; i++) {
                    if (client_socket_array[i]!= client_socket) {
                        send(client_socket_array[i], buffer, bytes_received, 0);
                    }
                }
            }
        } else {
            // Parent process
            close(client_socket);
        }
    }

    return 0;
}