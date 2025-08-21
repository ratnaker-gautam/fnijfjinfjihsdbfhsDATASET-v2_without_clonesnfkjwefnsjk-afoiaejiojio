//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void respond(int new_socket) {
    char buffer[BUFFER_SIZE];
    int read_size;
    char *response;
    
    // Read the incoming data
    memset(buffer, 0, BUFFER_SIZE);
    read_size = read(new_socket, buffer, BUFFER_SIZE - 1);
    if (read_size < 0) {
        perror("Failed to read from socket");
        close(new_socket);
        return;
    }

    // Determine the type of request and prepare the response
    if (strstr(buffer, "GET / ") != NULL) {
        response = "HTTP/1.1 200 OK\nContent-Type: text/html\n\n"
                   "<html><body><h1>Welcome to the C Browser Plugin Example!</h1>"
                   "<p>This is a simple web server written in C.</p>"
                   "</body></html>";
    } else if (strstr(buffer, "GET /about ") != NULL) {
        response = "HTTP/1.1 200 OK\nContent-Type: text/html\n\n"
                   "<html><body><h1>About Us</h1>"
                   "<p>This page is about the C Browser Plugin project.</p>"
                   "</body></html>";
    } else {
        response = "HTTP/1.1 404 NOT FOUND\nContent-Type: text/html\n\n"
                   "<html><body><h1>404 Not Found</h1>"
                   "<p>The page you are looking for does not exist.</p>"
                   "</body></html>";
    }

    // Send the response
    write(new_socket, response, strlen(response));
    close(new_socket);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Set options for the socket
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Setsockopt failed");
        exit(EXIT_FAILURE);
    }

    // Define the type of socket created
    address.sin_family = AF_INET; // IPv4
    address.sin_addr.s_addr = INADDR_ANY; // Accept connections on any IP
    address.sin_port = htons(PORT); // Port number

    // Bind the socket to the defined address and port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening on port %d...\n", PORT);

    // Accept incoming connections
    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, 
                     (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            continue;
        }
        printf("Connection accepted.\n");

        // Respond to the request
        respond(new_socket);
    }

    // Cleanup
    close(server_fd);
    return 0;
}