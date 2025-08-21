//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/un.h>

#define MAX_BACKLOG 5

int main(int argc, char **argv) {
    int server_fd, client_fd;
    struct sockaddr_un server_addr, client_addr;
    socklen_t client_addr_len;
    char buffer[256];

    // Create the server socket
    server_fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("socket");
        exit(1);
    }

    // Set up the server address
    memset(&server_addr, 0, sizeof(struct sockaddr_un));
    server_addr.sun_family = AF_UNIX;
    strcpy(server_addr.sun_path, "/tmp/simple_web_server");

    // Bind the socket to the address
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(struct sockaddr_un)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for connections
    if (listen(server_fd, MAX_BACKLOG) == -1) {
        perror("listen");
        exit(1);
    }

    // Accept a connection
    client_addr_len = sizeof(struct sockaddr_un);
    client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_addr_len);
    if (client_fd == -1) {
        perror("accept");
        exit(1);
    }

    // Read the request from the client
    if (read(client_fd, buffer, sizeof(buffer)) == -1) {
        perror("read");
        exit(1);
    }

    // Parse the request
    char *request_line = strtok(buffer, "\r\n");
    char *method = strtok(request_line, " ");
    char *path = strtok(NULL, " ");
    char *version = strtok(NULL, " ");

    // Check if the request is valid
    if (strcmp(method, "GET") != 0 || strcmp(version, "HTTP/1.1") != 0) {
        // Send a 400 Bad Request response
        sprintf(buffer, "HTTP/1.1 400 Bad Request\r\n\r\n");
        if (write(client_fd, buffer, strlen(buffer)) == -1) {
            perror("write");
            exit(1);
        }
    } else {
        // Send a 200 OK response with the requested file
        FILE *file = fopen(path, "r");
        if (file == NULL) {
            // Send a 404 Not Found response
            sprintf(buffer, "HTTP/1.1 404 Not Found\r\n\r\n");
            if (write(client_fd, buffer, strlen(buffer)) == -1) {
                perror("write");
                exit(1);
            }
        } else {
            // Send the file contents
            while (fgets(buffer, sizeof(buffer), file) != NULL) {
                if (write(client_fd, buffer, strlen(buffer)) == -1) {
                    perror("write");
                    exit(1);
                }
            }
            fclose(file);
        }
    }

    // Close the client connection
    close(client_fd);

    // Close the server socket
    close(server_fd);

    return 0;
}