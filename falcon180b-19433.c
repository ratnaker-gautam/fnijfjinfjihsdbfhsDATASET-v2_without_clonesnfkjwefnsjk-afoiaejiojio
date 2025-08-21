//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/wait.h>
#include <fcntl.h>

#define MAX_CLIENTS 1000
#define BUFFER_SIZE 8192

int main(int argc, char *argv[]) {
    int listen_socket, client_socket;
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;
    int addrlen = sizeof(client_addr);
    int client_count = 0;

    // Create socket
    if ((listen_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    // Bind socket
    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen on socket
    if (listen(listen_socket, MAX_CLIENTS) == -1) {
        perror("listen");
        exit(1);
    }

    while (1) {
        printf("Waiting for connection...\n");

        // Accept client connection
        if ((client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, &addrlen)) == -1) {
            perror("accept");
            exit(1);
        }

        client_count++;
        printf("Client %d connected\n", client_count);

        // Fork process for each client
        pid_t pid = fork();
        if (pid == 0) {
            // Child process
            close(listen_socket);
            char buffer[BUFFER_SIZE];
            int bytes_read;

            while ((bytes_read = recv(client_socket, buffer, BUFFER_SIZE, 0)) > 0) {
                // Send data to server
                send(client_socket, buffer, bytes_read, 0);
            }

            close(client_socket);
            exit(0);
        } else if (pid < 0) {
            perror("fork");
            exit(1);
        } else {
            // Parent process
            close(client_socket);
        }
    }

    close(listen_socket);
    return 0;
}