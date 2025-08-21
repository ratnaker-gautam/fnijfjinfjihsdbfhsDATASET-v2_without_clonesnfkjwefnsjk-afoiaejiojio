//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define MAX_CONNECTIONS 5

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void allow_connection(int new_socket) {
    char buffer[BUFFER_SIZE];
    int valread;

    // Read instruction from client
    valread = read(new_socket, buffer, BUFFER_SIZE);
    buffer[valread] = '\0';

    // Basic request interpretation
    printf("Received request: %s\n", buffer);
    if (strstr(buffer, "ALLOWED_ACTION") != NULL) {
        const char *response = "Action Allowed\n";
        send(new_socket, response, strlen(response), 0);
    } else {
        const char *response = "Action Denied\n";
        send(new_socket, response, strlen(response), 0);
    }
}

int create_server_socket() {
    int server_fd;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        error("Socket failed");
    }

    // Forcefully attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        error("setsockopt failed");
    }

    address.sin_family = AF_INET; // IPv4
    address.sin_addr.s_addr = INADDR_ANY; // Accept requests from any interface
    address.sin_port = htons(PORT); // Port number

    // Bind the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        error("Bind failed");
    }

    // Start listening for incoming connections
    if (listen(server_fd, MAX_CONNECTIONS) < 0) {
        error("Listening failed");
    }
    
    printf("Server listening on port %d\n", PORT);
    return server_fd;
}

int main() {
    int server_fd = create_server_socket();
    while (1) {
        struct sockaddr_in client_address;
        socklen_t client_addr_len = sizeof(client_address);
        int new_socket;

        // Accept a new connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&client_address, &client_addr_len)) < 0) {
            error("Accept failed");
        }

        printf("Connection established with %s:%d\n",
               inet_ntoa(client_address.sin_addr), ntohs(client_address.sin_port));
        
        // Handle the allowed connection
        allow_connection(new_socket);
        
        // Close the socket for this connection
        close(new_socket);
    }

    // Close the server socket before exiting (this line won't be reached in a never-ending loop)
    close(server_fd);
    return 0;
}