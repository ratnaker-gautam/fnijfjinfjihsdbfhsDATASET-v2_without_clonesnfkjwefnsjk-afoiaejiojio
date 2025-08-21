//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 80
#define MAX_CLIENTS 5
#define BUF_SIZE 1024

// Function to handle client requests
void handle_client(int client_fd) {
    char buf[BUF_SIZE];
    int n;

    // Read the request from the client
    n = read(client_fd, buf, BUF_SIZE);
    if (n < 0) {
        perror("Error reading from client");
        close(client_fd);
        return;
    }

    // Parse the request
    char *method = strtok(buf, " ");
    char *path = strtok(NULL, " ");
    char *version = strtok(NULL, "\r\n");

    // Check if the request is valid
    if (strcmp(method, "GET") != 0) {
        send(client_fd, "HTTP/1.1 405 Method Not Allowed\r\n", 31, 0);
        close(client_fd);
        return;
    }

    if (strcmp(version, "HTTP/1.1") != 0) {
        send(client_fd, "HTTP/1.1 505 HTTP Version Not Supported\r\n", 39, 0);
        close(client_fd);
        return;
    }

    // Get the file requested by the client
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        send(client_fd, "HTTP/1.1 404 Not Found\r\n", 23, 0);
        close(client_fd);
        return;
    }

    // Send the file to the client
    while ((n = fread(buf, 1, BUF_SIZE, file)) > 0) {
        send(client_fd, buf, n, 0);
    }

    fclose(file);
    close(client_fd);
}

// Main function
int main() {
    int server_fd, client_fd;
    socklen_t client_len;
    struct sockaddr_in server_addr, client_addr;

    // Create a socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Set up the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("Error listening for incoming connections");
        exit(1);
    }

    // Loop forever, accepting and handling client requests
    while (1) {
        client_len = sizeof(client_addr);
        client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
        if (client_fd < 0) {
            perror("Error accepting client connection");
            continue;
        }

        // Handle the client request in a separate thread
        pid_t pid = fork();
        if (pid == 0) {
            close(server_fd);
            handle_client(client_fd);
            exit(0);
        } else if (pid < 0) {
            perror("Error creating child process");
        } else {
            close(client_fd);
        }
    }

    // Close the server socket
    close(server_fd);

    return 0;
}