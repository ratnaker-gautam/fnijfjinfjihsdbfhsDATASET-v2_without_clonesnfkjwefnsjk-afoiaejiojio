//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define BUFFER_SIZE 1024

// Function to print the contents of a buffer
void print_buffer(char *buffer, int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%c", buffer[i]);
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];

    // Create socket for listening
    listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket == -1) {
        fprintf(stderr, "Error creating socket\n");
        exit(1);
    }

    // Set up server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind socket to server address
    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        fprintf(stderr, "Error binding socket\n");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(listen_socket, 5) == -1) {
        fprintf(stderr, "Error listening on socket\n");
        exit(1);
    }

    while (1) {
        // Accept incoming connection
        client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, NULL);
        if (client_socket == -1) {
            fprintf(stderr, "Error accepting connection\n");
            continue;
        }

        // Set up client address structure
        memset(buffer, 0, BUFFER_SIZE);
        sprintf(buffer, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nConnection: close\r\n\r\n<html><body><h1>Welcome to the Simple HTTP Proxy!</h1></body></html>");

        // Send response to client
        send(client_socket, buffer, strlen(buffer), 0);

        // Close client socket
        close(client_socket);
    }

    return 0;
}