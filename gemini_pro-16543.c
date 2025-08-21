//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>

#define MAX_CLIENTS 5
#define BUFF_SIZE 1024

int main() {
    int server_fd, new_socket, valread, file_fd;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    int opt = 1;
    int client_fds[MAX_CLIENTS];
    char buffer[BUFF_SIZE];
    char *response = "HTTP/1.1 200 OK\nContent-Type: text/html\nContent-Length: 10\n\nHello world";

    // Create and bind a socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }
    
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(3000);

    if (bind(server_fd, (struct sockaddr *) &address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for connections
    if (listen(server_fd, 5) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    // Accept connections and serve them
    for (;;) {
        // Accept a new connection
        new_socket = accept(server_fd, (struct sockaddr *) &address, (socklen_t *) &addrlen);
        if (new_socket < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Read the request from the client
        valread = read(new_socket, buffer, BUFF_SIZE);
        if (valread < 0) {
            perror("read failed");
            exit(EXIT_FAILURE);
        }

        // Parse the request and get the file name
        char *file_name = strtok(buffer, " ");
        if (strcmp(file_name, "GET") != 0) {
            // Not a GET request, send an error response
            send(new_socket, "HTTP/1.1 400 Bad Request\n", 24, 0);
            send(new_socket, "Content-Type: text/html\n", 24, 0);
            send(new_socket, "Content-Length: 15\n\n", 21, 0);
            send(new_socket, "Bad Request", 11, 0);
            close(new_socket);
            continue;
        }

        file_name = strtok(NULL, " ");
        if (file_name == NULL) {
            // No file name specified, send an error response
            send(new_socket, "HTTP/1.1 400 Bad Request\n", 24, 0);
            send(new_socket, "Content-Type: text/html\n", 24, 0);
            send(new_socket, "Content-Length: 15\n\n", 21, 0);
            send(new_socket, "Bad Request", 11, 0);
            close(new_socket);
            continue;
        }

        if (strlen(file_name) > 1 && file_name[0] == '/' && file_name[1] == '~') {
            // The file name is a tilde path, replace it with the home directory
            file_name = &file_name[2];
        }

        // Open the file
        file_fd = open(file_name, O_RDONLY);
        if (file_fd < 0) {
            // File not found, send an error response
            send(new_socket, "HTTP/1.1 404 Not Found\n", 23, 0);
            send(new_socket, "Content-Type: text/html\n", 24, 0);
            send(new_socket, "Content-Length: 16\n\n", 21, 0);
            send(new_socket, "File Not Found", 14, 0);
            close(new_socket);
            continue;
        }

        // Send a 200 OK response and the file contents
        send(new_socket, response, strlen(response), 0);
        while ((valread = read(file_fd, buffer, BUFF_SIZE)) > 0) {
            send(new_socket, buffer, valread, 0);
        }

        // Close the file and the socket
        close(file_fd);
        close(new_socket);
    }

    return 0;
}