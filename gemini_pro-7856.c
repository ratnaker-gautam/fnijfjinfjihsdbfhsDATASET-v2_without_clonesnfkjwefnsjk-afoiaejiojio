//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];
    int n;

    // Create a server socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("socket");
        exit(1);
    }

    // Set the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    // Bind the server socket to the server address
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_fd, 10) == -1) {
        perror("listen");
        exit(1);
    }

    // Main loop
    while (1) {
        // Accept an incoming connection
        client_fd = accept(server_fd, (struct sockaddr *)&client_addr, (socklen_t *)&client_addr);
        if (client_fd == -1) {
            perror("accept");
            continue;
        }

        // Read the request from the client
        n = read(client_fd, buffer, sizeof(buffer));
        if (n == -1) {
            perror("read");
            close(client_fd);
            continue;
        }

        // Parse the request
        char *method = strtok(buffer, " ");
        char *path = strtok(NULL, " ");
        char *version = strtok(NULL, "\r\n");

        // Check if the request is valid
        if (strcmp(method, "GET") != 0 || strcmp(version, "HTTP/1.1") != 0) {
            // Send a 400 Bad Request response
            write(client_fd, "HTTP/1.1 400 Bad Request\r\n\r\n", 27);
            close(client_fd);
            continue;
        }

        // Send a 200 OK response
        write(client_fd, "HTTP/1.1 200 OK\r\n\r\n", 18);

        // Send the requested resource
        FILE *file = fopen(path, "r");
        if (file == NULL) {
            // Send a 404 Not Found response
            write(client_fd, "HTTP/1.1 404 Not Found\r\n\r\n", 26);
            close(client_fd);
            continue;
        }

        while (fgets(buffer, sizeof(buffer), file) != NULL) {
            write(client_fd, buffer, strlen(buffer));
        }

        fclose(file);

        // Close the client connection
        close(client_fd);
    }

    // Close the server socket
    close(server_fd);

    return 0;
}