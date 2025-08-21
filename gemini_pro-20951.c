//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define MAX_CLIENTS 10

int main(void)
{
    // What the heck, we're making a web server!

    // Create the server socket
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        exit(1);
    }

    // Set up the server address
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the address
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("listen");
        exit(1);
    }

    // Accept incoming connections forever!
    while (1) {
        // Accept a new connection
        int client_fd = accept(server_fd, NULL, NULL);
        if (client_fd < 0) {
            perror("accept");
            continue;
        }

        // Read the request
        char request[1024];
        if (read(client_fd, request, sizeof(request)) < 0) {
            perror("read");
            close(client_fd);
            continue;
        }

        // Parse the request
        char *method = strtok(request, " ");
        char *uri = strtok(NULL, " ");
        char *version = strtok(NULL, "\r\n");

        // Check if the request is valid
        if (strcmp(method, "GET") != 0 || strcmp(version, "HTTP/1.1") != 0) {
            // Send a 400 Bad Request response
            char *response = "HTTP/1.1 400 Bad Request\r\n\r\n";
            if (write(client_fd, response, strlen(response)) < 0) {
                perror("write");
            }
            close(client_fd);
            continue;
        }

        // Send a 200 OK response
        char *content = "<h1>Hello, world!</h1>";
        char *response = "HTTP/1.1 200 OK\r\nContent-Length: %d\r\nContent-Type: text/html\r\n\r\n%s";
        char buffer[1024];
        sprintf(buffer, response, strlen(content), content);
        if (write(client_fd, buffer, strlen(buffer)) < 0) {
            perror("write");
        }

        // Close the connection
        close(client_fd);
    }

    // Close the server socket
    close(server_fd);

    return 0;
}