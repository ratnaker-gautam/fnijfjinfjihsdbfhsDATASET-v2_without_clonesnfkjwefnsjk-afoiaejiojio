//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: Linus Torvalds
// Linus Torvalds style C Simple Web Server

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/types.h>

// Some macros to make life easier
#define PORT 8080
#define MAX_BUFFER 1024
#define CR "\r"
#define LF "\n"
#define CRLF "\r\n"
#define HTTP_OK "HTTP/1.1 200 OK" CRLF

// Function to handle HTTP requests
void handle_request(int client_socket) {
    // Read the request from the client
    char buffer[MAX_BUFFER];
    int bytes_read = read(client_socket, buffer, MAX_BUFFER - 1);
    if (bytes_read == -1) {
        perror("read");
        return;
    }

    // Parse the request
    char *method = strtok(buffer, " ");
    char *path = strtok(NULL, " ");
    char *version = strtok(NULL, "\r\n");

    // Check if the HTTP version is supported
    if (!strcmp(version, "HTTP/1.0") || !strcmp(version, "HTTP/1.1")) {
        // Check if the method is supported
        if (!strcmp(method, "GET") || !strcmp(method, "HEAD")) {
            // Check if the path is valid
            if (!strcmp(path, "/") || !strcmp(path, "/index.html")) {
                // Send the HTTP response
                write(client_socket, HTTP_OK, strlen(HTTP_OK));
                write(client_socket, "Content-Type: text/html" CRLF, strlen("Content-Type: text/html" CRLF));
                write(client_socket, CRLF, strlen(CRLF));
                write(client_socket, "<html>" CRLF, strlen("<html>" CRLF));
                write(client_socket, "<body>" CRLF, strlen("<body>" CRLF));
                write(client_socket, "<h1>Hello, world!</h1>" CRLF, strlen("<h1>Hello, world!</h1>" CRLF));
                write(client_socket, "</body>" CRLF, strlen("</body>" CRLF));
                write(client_socket, "</html>" CRLF, strlen("</html>" CRLF));
            } else {
                // Send a 404 Not Found response
                write(client_socket, "HTTP/1.1 404 Not Found" CRLF, strlen("HTTP/1.1 404 Not Found" CRLF));
                write(client_socket, "Content-Type: text/plain" CRLF, strlen("Content-Type: text/plain" CRLF));
                write(client_socket, CRLF, strlen(CRLF));
                write(client_socket, "404 Not Found" CRLF, strlen("404 Not Found" CRLF));
            }
        } else {
            // Send a 501 Not Implemented response
            write(client_socket, "HTTP/1.1 501 Not Implemented" CRLF, strlen("HTTP/1.1 501 Not Implemented" CRLF));
            write(client_socket, "Content-Type: text/plain" CRLF, strlen("Content-Type: text/plain" CRLF));
            write(client_socket, CRLF, strlen(CRLF));
            write(client_socket, "501 Not Implemented" CRLF, strlen("501 Not Implemented" CRLF));
        }
    } else {
        // Send a 505 HTTP Version Not Supported response
        write(client_socket, "HTTP/1.1 505 HTTP Version Not Supported" CRLF, strlen("HTTP/1.1 505 HTTP Version Not Supported" CRLF));
        write(client_socket, "Content-Type: text/plain" CRLF, strlen("Content-Type: text/plain" CRLF));
        write(client_socket, CRLF, strlen(CRLF));
        write(client_socket, "505 HTTP Version Not Supported" CRLF, strlen("505 HTTP Version Not Supported" CRLF));
    }

    // Close the client socket
    close(client_socket);
}

// Main function
int main(int argc, char **argv) {
    // Create a new socket
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set the socket options
    int optval = 1;
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval));

    // Bind the socket to the port
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(server_socket, 10) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Accept incoming connections
    while (1) {
        struct sockaddr_in client_address;
        socklen_t client_address_len = sizeof(client_address);
        int client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_len);
        if (client_socket == -1) {
            perror("accept");
            return EXIT_FAILURE;
        }

        // Handle the request
        handle_request(client_socket);
    }

    // Close the server socket
    close(server_socket);

    return EXIT_SUCCESS;
}