//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void respond_shape(const char *input, char *response) {
    if (strcmp(input, "circle") == 0) {
        sprintf(response, "This is a Circle: ( x^2 + y^2 = r^2 )");
    } else if (strcmp(input, "square") == 0) {
        sprintf(response, "This is a Square: ( area = side^2 )");
    } else if (strcmp(input, "triangle") == 0) {
        sprintf(response, "This is a Triangle: ( area = 0.5 * base * height )");
    } else {
        sprintf(response, "Shape not recognized. Available: circle, square, triangle.");
    }
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    char response[BUFFER_SIZE];

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Forcefully attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options failed");
        exit(EXIT_FAILURE);
    }

    // Configure the server address structure
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the specified port and address
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening on port %d...\n", PORT);

    while (1) {
        // Accept incoming connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, \
                                  (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        // Read from the socket
        int read_bytes = read(new_socket, buffer, BUFFER_SIZE);
        buffer[read_bytes] = '\0';
        printf("Received request: %s\n", buffer);

        // Process the incoming request and change response based on input
        respond_shape(buffer, response);
        printf("Sending response: %s\n", response);

        // Send response to the client
        send(new_socket, response, strlen(response), 0);
        printf("Response sent\n");

        // Close the socket
        close(new_socket);
    }

    return 0;
}