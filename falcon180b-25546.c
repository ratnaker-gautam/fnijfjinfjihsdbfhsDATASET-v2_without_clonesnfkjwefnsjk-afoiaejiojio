//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <signal.h>

#define BUF_SIZE 1024

// Function to handle child process
void handle_child(int client_socket) {
    char buffer[BUF_SIZE];
    while (true) {
        int bytes_read = read(client_socket, buffer, BUF_SIZE);
        if (bytes_read <= 0) {
            break;
        }
        write(STDOUT_FILENO, buffer, bytes_read);
    }
    close(client_socket);
    exit(0);
}

// Function to handle server connection
void handle_server(int server_socket) {
    char buffer[BUF_SIZE];
    while (true) {
        int bytes_read = read(server_socket, buffer, BUF_SIZE);
        if (bytes_read <= 0) {
            break;
        }
        write(STDOUT_FILENO, buffer, bytes_read);
    }
    close(server_socket);
    exit(0);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int opt = 1;
    int addrlen = sizeof(client_addr);

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set options on socket
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    // Bind socket
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen on socket
    if (listen(server_socket, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (true) {
        // Accept connection
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen)) == -1) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        // Fork child process
        pid_t pid = fork();
        if (pid == -1) {
            perror("fork");
            exit(EXIT_FAILURE);
        } else if (pid > 0) {
            // Parent process
            close(client_socket);
        } else {
            // Child process
            close(server_socket);
            handle_child(client_socket);
            exit(0);
        }
    }

    return 0;
}