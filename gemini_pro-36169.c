//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: grateful
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>

#define BACKLOG 100
#define BUFFER_SIZE 1024

// Handle incoming HTTP requests
void handle_request(int client_fd) {
    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;
    char *request_line;
    char *method, *path, *version;
    int status_code;
    char *response_body;

    // Read the request line
    bytes_read = read(client_fd, buffer, BUFFER_SIZE - 1);
    if (bytes_read <= 0) {
        perror("read");
        return;
    }
    buffer[bytes_read] = '\0';

    // Parse the request line
    request_line = strtok(buffer, "\r\n");
    method = strtok(request_line, " ");
    path = strtok(NULL, " ");
    version = strtok(NULL, " ");
    
    if(strcmp(method, "GET") == 0) {
        printf("Returning a grateful message.\n");
        status_code = 200;
        response_body = "<h1>Thank you for using our proxy!</h1>";
    } else {
        status_code = 405;
        response_body = "<h1>Method Not Allowed</h1>";
    }
    
    
    // Send the response header
    dprintf(client_fd, "HTTP/1.1 %d %s\r\n", status_code, status_code == 200 ? "OK" : "Method Not Allowed");
    dprintf(client_fd, "Content-Length: %zu\r\n", strlen(response_body));
    dprintf(client_fd, "Connection: close\r\n");
    dprintf(client_fd, "Content-Type: text/html\r\n");
    dprintf(client_fd, "\r\n");

    // Send the response body
    dprintf(client_fd, "%s", response_body);

    // Close the connection
    close(client_fd);
}

int main(int argc, char *argv[]) {
    int listen_fd, client_fd;
    socklen_t sin_size;
    struct sockaddr_in serv_addr, cli_addr;

    // Create the listening socket
    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set the listening socket options
    int on = 1;
    if (setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &on, sizeof(on)) == -1) {
        perror("setsockopt");
        return EXIT_FAILURE;
    }

    // Bind the listening socket to the address
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    if (bind(listen_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(listen_fd, BACKLOG) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Accept incoming connections and handle requests
    while (1) {
        sin_size = sizeof(cli_addr);
        client_fd = accept(listen_fd, (struct sockaddr *)&cli_addr, &sin_size);
        if (client_fd == -1) {
            perror("accept");
            continue;
        }

        handle_request(client_fd);
    }

    // Close the listening socket
    close(listen_fd);

    return EXIT_SUCCESS;
}