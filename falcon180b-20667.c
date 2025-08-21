//Falcon-180B DATASET v1.0 Category: Networking ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>

#define PORT 8080
#define BACKLOG 10
#define MAX_REQUEST_SIZE 1024
#define TRUE 1
#define FALSE 0

// Function to log errors
void log_error(char *msg) {
    fprintf(stderr, "Error: %s\n", msg);
}

// Function to handle client requests
void handle_request(int client_socket) {
    char request[MAX_REQUEST_SIZE];
    memset(request, 0, MAX_REQUEST_SIZE);
    int bytes_received = recv(client_socket, request, MAX_REQUEST_SIZE, 0);
    if (bytes_received <= 0) {
        log_error("Failed to receive request");
        return;
    }
    printf("Received request: %s\n", request);

    // Send response
    char response[MAX_REQUEST_SIZE];
    sprintf(response, "HTTP/1.1 200 OK\r\nContent-Length: %d\r\n\r\nHello, World!", strlen(request));
    send(client_socket, response, strlen(response), 0);
}

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        log_error("Failed to create socket");
        return 1;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        log_error("Failed to bind socket");
        return 1;
    }

    if (listen(server_socket, BACKLOG) == -1) {
        log_error("Failed to listen on socket");
        return 1;
    }

    printf("Server started on port %d\n", PORT);

    while (TRUE) {
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket == -1) {
            log_error("Failed to accept connection");
            continue;
        }

        printf("Client connected\n");

        pid_t pid = fork();
        if (pid == -1) {
            log_error("Failed to fork");
            close(client_socket);
            continue;
        } else if (pid == 0) {
            close(server_socket);
            handle_request(client_socket);
            close(client_socket);
            exit(0);
        } else {
            close(client_socket);
        }
    }

    close(server_socket);
    return 0;
}