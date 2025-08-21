//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 256

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read;
    
    while ((bytes_read = read(client_socket, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[bytes_read] = '\0';  // Null-terminate the string
        printf("Client: %s", buffer);

        // Echo the same message back to the client
        write(client_socket, buffer, bytes_read);
    }

    if (bytes_read == -1) {
        perror("Error reading from client");
    }

    close(client_socket);
}

int main() {
    int server_socket, client_socket, c;
    struct sockaddr_in server_addr, client_addr;

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("Could not create socket");
        exit(EXIT_FAILURE);
    }
    printf("Socket created\n");
    
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    printf("Bind done\n");

    // Listen for incoming connections
    listen(server_socket, MAX_CLIENTS);
    printf("Waiting for incoming connections...\n");
    c = sizeof(struct sockaddr_in);

    while (1) {
        // Accept incoming connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, (socklen_t*)&c);
        if (client_socket < 0) {
            perror("Accept failed");
            continue; // Handle the next connection without terminating
        }
        
        printf("Connection accepted\n");
        if (fork() == 0) {
            // Child process
            close(server_socket); // Close the server socket in child
            handle_client(client_socket);
            exit(0);
        }
        close(client_socket); // Parent process closes the socket
    }

    close(server_socket);
    return 0;
}