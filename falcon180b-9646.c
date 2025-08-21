//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int opt = 1;
    int addrlen = sizeof(struct sockaddr_in);

    // Create socket
    if ((listen_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set options on the socket
    if (setsockopt(listen_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to an address and port
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(listen_socket, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        // Accept a new connection
        if ((client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen)) == -1) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("New connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Fork a new process to handle the connection
        pid_t pid = fork();

        if (pid == 0) {
            // Child process
            close(listen_socket);

            // Send request to server
            char request[BUFFER_SIZE];
            sprintf(request, "GET / HTTP/1.1\r\nHost: %s:%d\r\nConnection: close\r\n\r\n", inet_ntoa(server_addr.sin_addr), ntohs(server_addr.sin_port));

            send(client_socket, request, strlen(request), 0);

            // Receive response from server
            char response[BUFFER_SIZE];
            int bytes_received = 0;

            while ((bytes_received = recv(client_socket, response + bytes_received, BUFFER_SIZE - bytes_received, 0)) > 0) {
                // Do something with the response
            }

            close(client_socket);
            exit(EXIT_SUCCESS);
        } else if (pid > 0) {
            // Parent process
            close(client_socket);
        } else {
            // Error forking process
            perror("fork");
            exit(EXIT_FAILURE);
        }
    }

    return 0;
}