//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define PORT 8080
#define MAX_CLIENTS 10

int main(int argc, char **argv) {
    int server_socket, new_socket, client_socket[MAX_CLIENTS], max_clients = 0;
    struct sockaddr_in server_addr, client_addr;
    int opt = 1;
    int addrlen = sizeof(client_addr);

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set options on the socket
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        printf("Error setting socket option\n");
        exit(1);
    }

    // Bind the socket
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error binding socket\n");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_socket, 3) < 0) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Server is listening on port %d\n", PORT);

    while (1) {
        // Accept a new connection
        if ((new_socket = accept(server_socket, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen)) < 0) {
            printf("Error accepting connection\n");
            exit(1);
        }

        // Check if the maximum number of clients has been reached
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (client_socket[i] == 0) {
                client_socket[i] = new_socket;
                max_clients++;
                break;
            }
        }

        if (max_clients == MAX_CLIENTS) {
            send(new_socket, "Server is full. Please try again later.\n", strlen("Server is full. Please try again later.\n"), 0);
            close(new_socket);
            continue;
        }

        // Spawn a new process to handle the client
        pid_t pid = fork();

        if (pid < 0) {
            printf("Error forking process\n");
            exit(1);
        } else if (pid == 0) {
            // Child process
            close(server_socket);

            // Send welcome message to client
            send(new_socket, "Welcome to the server!\n", strlen("Welcome to the server!\n"), 0);

            // Receive messages from client and echo them back
            char buffer[BUFFER_SIZE];
            while (1) {
                memset(buffer, 0, BUFFER_SIZE);
                int bytes_received = recv(new_socket, buffer, BUFFER_SIZE, 0);

                if (bytes_received <= 0) {
                    break;
                }

                send(new_socket, buffer, bytes_received, 0);
            }

            close(new_socket);
            exit(0);
        } else {
            // Parent process
            close(new_socket);
        }
    }

    return 0;
}