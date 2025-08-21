//GEMINI-pro DATASET v1.0 Category: Firewall ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    // Create a socket.
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to an address and port.
    struct sockaddr_in address;
    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(80);
    if (bind(socket_fd, (struct sockaddr *)&address, sizeof(address)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for connections.
    if (listen(socket_fd, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Accept connections.
    while (1) {
        int client_fd = accept(socket_fd, NULL, NULL);
        if (client_fd == -1) {
            perror("accept");
            continue;
        }

        // Create a child process to handle the connection.
        if (!fork()) {
            // Close the listening socket in the child process.
            close(socket_fd);

            // Read the request from the client.
            char request[1024];
            memset(request, 0, sizeof(request));
            if (read(client_fd, request, sizeof(request)) == -1) {
                perror("read");
                exit(EXIT_FAILURE);
            }

            // Parse the request.
            char *method = strtok(request, " ");
            char *path = strtok(NULL, " ");
            char *version = strtok(NULL, "\r\n");

            // Check if the request is valid.
            if (strcmp(method, "GET") != 0 || strcmp(version, "HTTP/1.1") != 0) {
                // Send a 400 Bad Request response.
                char response[] = "HTTP/1.1 400 Bad Request\r\n\r\n";
                if (write(client_fd, response, strlen(response)) == -1) {
                    perror("write");
                    exit(EXIT_FAILURE);
                }
            } else {
                // Send a 200 OK response.
                char response[] = "HTTP/1.1 200 OK\r\n\r\n";
                if (write(client_fd, response, strlen(response)) == -1) {
                    perror("write");
                    exit(EXIT_FAILURE);
                }

                // Send the requested file.
                FILE *file = fopen(path, "r");
                if (file == NULL) {
                    // Send a 404 Not Found response.
                    char response[] = "HTTP/1.1 404 Not Found\r\n\r\n";
                    if (write(client_fd, response, strlen(response)) == -1) {
                        perror("write");
                        exit(EXIT_FAILURE);
                    }
                } else {
                    char buffer[1024];
                    while (fgets(buffer, sizeof(buffer), file) != NULL) {
                        if (write(client_fd, buffer, strlen(buffer)) == -1) {
                            perror("write");
                            exit(EXIT_FAILURE);
                        }
                    }
                    fclose(file);
                }
            }

            // Close the client connection.
            close(client_fd);

            // Exit the child process.
            exit(EXIT_SUCCESS);
        }

        // Close the client connection in the parent process.
        close(client_fd);
    }

    // Close the listening socket.
    close(socket_fd);

    return 0;
}