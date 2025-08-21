//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define MAX_CONNECTIONS 10

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // Read data from client
    if ((bytes_read = read(client_socket, buffer, sizeof(buffer) - 1)) <= 0) {
        perror("Failed to read from client");
        close(client_socket);
        return;
    }
    
    // Null-terminate the buffer
    buffer[bytes_read] = '\0';
    printf("Received from client: %s\n", buffer);

    // Construct a simple firewall response
    const char *response;
    if (strstr(buffer, "BLOCK") != NULL) {
        response = "Host is blocked!\n";
    } else {
        response = "Welcome to the firewall!\n";
    }

    // Send response to client
    write(client_socket, response, strlen(response));
    close(client_socket);
}

int main() {
    int server_fd, client_socket;
    struct sockaddr_in server_address, client_address;
    socklen_t address_len = sizeof(client_address);

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Setting up the server address
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    // Binding the socket to the address
    if (bind(server_fd, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
        perror("Bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // Listening for incoming connections
    if (listen(server_fd, MAX_CONNECTIONS) < 0) {
        perror("Listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }
    
    printf("Firewall server listening on port %d...\n", PORT);

    // Main loop to accept clients
    while (1) {
        client_socket = accept(server_fd, (struct sockaddr*)&client_address, &address_len);
        
        if (client_socket < 0) {
            perror("Accept failed");
            continue; // Continue if accept fails
        }
        
        printf("Accepted a connection from %s:%d\n",
               inet_ntoa(client_address.sin_addr),
               ntohs(client_address.sin_port));

        // Handle the client in a simple way
        handle_client(client_socket);
    }

    // Cleanup (not reachable due to infinite loop)
    close(server_fd);
    return 0;
}