//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/wait.h>

#define PORT 8080
#define MAX_CONNECTIONS 5

int main() {
    int server_socket, client_socket, addr_len;
    struct sockaddr_in server_addr, client_addr;

    // Create server socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Error creating server socket");
        return -1;
    }

    // Set server socket options
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding server socket");
        return -1;
    }

    if (listen(server_socket, MAX_CONNECTIONS) < 0) {
        perror("Error listening on server socket");
        return -1;
    }

    while (1) {
        // Accept client connection
        addr_len = sizeof(client_addr);
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket < 0) {
            perror("Error accepting client connection");
            continue;
        }

        // Create child process to handle client
        pid_t pid = fork();
        if (pid < 0) {
            perror("Error creating child process");
            close(client_socket);
            continue;
        } else if (pid == 0) {
            // Child process
            close(server_socket);

            // Receive message from client
            char buffer[1024];
            int recv_len = recv(client_socket, buffer, sizeof(buffer), 0);
            if (recv_len < 0) {
                perror("Error receiving message from client");
                exit(1);
            }

            // Send response to client
            char response[] = "Hello from server!";
            int send_len = send(client_socket, response, strlen(response), 0);
            if (send_len < 0) {
                perror("Error sending response to client");
                exit(1);
            }

            close(client_socket);
            exit(0);
        } else {
            // Parent process
            close(client_socket);
        }
    }

    close(server_socket);
    return 0;
}