//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

// Function to read data from the client
int read_client(int client_socket) {
    char buffer[1024];
    int bytes_read = 0;
    while (bytes_read < 1024) {
        bytes_read += read(client_socket, buffer + bytes_read, 1024 - bytes_read);
        if (bytes_read == 0) {
            printf("Client disconnected.\n");
            break;
        }
    }
    return bytes_read;
}

// Function to write data to the client
int write_client(int client_socket, char* data, int len) {
    int bytes_written = 0;
    while (bytes_written < len) {
        bytes_written += write(client_socket, data + bytes_written, len - bytes_written);
        if (bytes_written == len) {
            break;
        }
    }
    return bytes_written;
}

// Function to handle client requests
void handle_request(int client_socket, char* request) {
    char response[1024];
    // Parse the request and generate the response
    strcpy(response, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><body><h1>Hello, World!</h1></body></html>");

    // Write the response to the client
    write_client(client_socket, response, strlen(response));
}

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    int addrlen = sizeof(client_addr);

    // Create a socket and bind it to the specified port
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 5) == -1) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    while (1) {
        printf("Waiting for connection...\n");

        // Accept a connection from a client
        if ((client_fd = accept(server_fd, (struct sockaddr*)&client_addr, (socklen_t*)&addrlen)) == -1) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        printf("Connected to client.\n");

        // Read the request from the client
        char request[1024];
        int n = read_client(client_fd);
        printf("Received request: %s\n", request);

        // Handle the request
        handle_request(client_fd, request);

        // Close the client connection
        close(client_fd);
    }

    close(server_fd);
    return 0;
}