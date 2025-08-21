//Falcon2-11B DATASET v1.0 Category: Email Client ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SERVER_PORT 8080
#define BUFFER_SIZE 1024

int main() {
    // Create a socket
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0) {
        perror("Error creating socket");
        return 1;
    }
    
    // Initialize the socket's address structure
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;
    
    // Bind the socket to the address structure
    if (bind(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        return 1;
    }
    
    // Start listening for incoming connections
    if (listen(socket_fd, 5) < 0) {
        perror("Error listening on socket");
        return 1;
    }
    
    // Accept incoming connections
    while (1) {
        int client_fd = accept(socket_fd, NULL, NULL);
        if (client_fd < 0) {
            perror("Error accepting connection");
            continue;
        }
        
        // Read the email
        char buffer[BUFFER_SIZE];
        while (1) {
            ssize_t bytes_read = recv(client_fd, buffer, BUFFER_SIZE, 0);
            if (bytes_read <= 0) {
                break;
            }
            printf("Received: %s\n", buffer);
        }
        
        // Write the email to a file
        FILE *file = fopen("email.txt", "w");
        fprintf(file, "To: %s\n", buffer);
        fclose(file);
        
        // Close the connection
        close(client_fd);
    }
    
    // Close the socket
    close(socket_fd);
    return 0;
}