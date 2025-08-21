//Falcon2-11B DATASET v1.0 Category: Smart home automation ; Style: ultraprecise
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

// Function to handle incoming TCP connections
void handle_client(int client_socket) {
    char buffer[1024];
    while (1) {
        int bytes_read = recv(client_socket, buffer, sizeof(buffer), 0);
        if (bytes_read == 0) {
            close(client_socket);
            break;
        }
        if (bytes_read < 0) {
            perror("Error receiving data from client");
            close(client_socket);
            break;
        }
        printf("Received message from client: %s\n", buffer);
        send(client_socket, "ACK\n", 4, 0);
    }
}

// Main function
int main() {
    // Create a TCP socket
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Set socket options
    int yes = 1;
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(int));

    // Set up server address and port
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(8080);

    // Bind socket to address and port
    if (bind(server_socket, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Start listening for connections
    if (listen(server_socket, 5) < 0) {
        perror("Error listening for connections");
        exit(1);
    }

    // Accept incoming connections
    int client_socket;
    while ((client_socket = accept(server_socket, NULL, NULL)) >= 0) {
        if (fork() == 0) {
            // Child process
            close(server_socket);
            handle_client(client_socket);
        } else {
            // Parent process
            close(client_socket);
        }
    }

    // Close socket
    close(server_socket);
    return 0;
}