//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <sys/wait.h>
#include <signal.h>

#define PORT 8080
#define BACKLOG 10

void handle_client(int client_socket) {
    char buffer[1024];
    int bytes_received;

    // Receive request from client
    bytes_received = recv(client_socket, buffer, sizeof(buffer), 0);
    if (bytes_received < 0) {
        perror("recv");
        close(client_socket);
        return;
    }

    // Parse request
    char *request = strtok(buffer, " ");
    char *path = strtok(NULL, " ");
    char *version = strtok(NULL, "\r\n");

    // Check if request is valid
    if (strcmp(request, "GET") != 0) {
        send_error(client_socket, 405, "Method Not Allowed");
        close(client_socket);
        return;
    }
    if (strcmp(version, "HTTP/1.1") != 0) {
        send_error(client_socket, 505, "HTTP Version Not Supported");
        close(client_socket);
        return;
    }

    // Get file from path
    char file_path[1024];
    strcpy(file_path, ".");
    strcat(file_path, path);
    FILE *file = fopen(file_path, "rb");
    if (file == NULL) {
        send_error(client_socket, 404, "Not Found");
        close(client_socket);
        return;
    }

    // Send response to client
    send_response(client_socket, 200, "OK", file);
    fclose(file);
    close(client_socket);
}

void send_response(int client_socket, int status_code, char *status_message, FILE *file) {
    char buffer[1024];
    int bytes_sent;

    // Create response header
    sprintf(buffer, "HTTP/1.1 %d %s\r\n", status_code, status_message);
    strcat(buffer, "Content-Type: text/html\r\n");
    strcat(buffer, "Connection: close\r\n");
    strcat(buffer, "\r\n");

    // Send response header
    bytes_sent = send(client_socket, buffer, strlen(buffer), 0);
    if (bytes_sent < 0) {
        perror("send");
        close(client_socket);
        return;
    }

    // Send file data
    while (!feof(file)) {
        size_t bytes_read = fread(buffer, 1, sizeof(buffer), file);
        if (bytes_read <= 0) {
            break;
        }
        bytes_sent = send(client_socket, buffer, bytes_read, 0);
        if (bytes_sent < 0) {
            perror("send");
            close(client_socket);
            return;
        }
    }
}

void send_error(int client_socket, int status_code, char *status_message) {
    char buffer[1024];
    int bytes_sent;

    // Create error response
    sprintf(buffer, "HTTP/1.1 %d %s\r\n", status_code, status_message);
    strcat(buffer, "Content-Type: text/html\r\n");
    strcat(buffer, "Connection: close\r\n");
    strcat(buffer, "\r\n");
    strcat(buffer, "<h1>");
    strcat(buffer, status_message);
    strcat(buffer, "</h1>");

    // Send error response
    bytes_sent = send(client_socket, buffer, strlen(buffer), 0);
    if (bytes_sent < 0) {
        perror("send");
        close(client_socket);
        return;
    }
}

void handle_signal(int signum) {
    pid_t pid;

    while ((pid = waitpid(-1, NULL, WNOHANG)) > 0) {
        printf("Child process with PID %d exited\n", pid);
    }
}

int main() {
    int server_socket, client_socket, addr_len;
    struct sockaddr_in server_addr, client_addr;

    // Create server socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind server socket to address
    if (bind(server_socket, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, BACKLOG) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Install signal handler for SIGCHLD
    signal(SIGCHLD, handle_signal);

    // Accept incoming connections
    while (1) {
        // Accept connection from client
        addr_len = sizeof(client_addr);
        client_socket = accept(server_socket, (struct sockaddr *) &client_addr, &addr_len);
        if (client_socket < 0) {
            perror("accept");
            continue;
        }

        // Create child process to handle client
        pid_t pid = fork();
        if (pid == 0) {
            close(server_socket);
            handle_client(client_socket);
            exit(EXIT_SUCCESS);
        } else if (pid < 0) {
            perror("fork");
            close(client_socket);
            continue;
        } else {
            close(client_socket);
        }
    }

    // Close server socket
    close(server_socket);
    return 0;
}