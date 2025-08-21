//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    // Initialize variables
    int server_sockfd, client_sockfd, len;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    
    // Create a socket
    server_sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sockfd < 0) {
        perror("socket");
        exit(1);
    }
    
    // Set server address
    bzero(&server_addr, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    
    // Bind the socket to the address
    if (bind(server_sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(1);
    }
    
    // Listen for incoming connections
    if (listen(server_sockfd, 5) < 0) {
        perror("listen");
        exit(1);
    }
    
    // Accept incoming connections
    while (1) {
        len = sizeof(client_addr);
        client_sockfd = accept(server_sockfd, (struct sockaddr *)&client_addr, &len);
        if (client_sockfd < 0) {
            perror("accept");
            continue;
        }
        
        // Spawn a child process to handle the connection
        if (fork() == 0) {
            // Close the server socket in the child process
            close(server_sockfd);
            
            // Receive data from the client
            bzero(buffer, BUFFER_SIZE);
            if (read(client_sockfd, buffer, BUFFER_SIZE) < 0) {
                perror("read");
                exit(1);
            }
            
            // Process the data
            printf("Received data: %s\n", buffer);
            
            // Send data back to the client
            bzero(buffer, BUFFER_SIZE);
            strcpy(buffer, "Hello from the server!");
            if (write(client_sockfd, buffer, strlen(buffer)) < 0) {
                perror("write");
                exit(1);
            }
            
            // Close the client socket
            close(client_sockfd);
            
            // Exit the child process
            exit(0);
        }
        
        // Close the client socket in the parent process
        close(client_sockfd);
    }
    
    // Close the server socket
    close(server_sockfd);
    
    return 0;
}