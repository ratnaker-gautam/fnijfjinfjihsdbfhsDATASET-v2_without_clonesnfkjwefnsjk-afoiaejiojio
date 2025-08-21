//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

// Define the port number for the server
#define PORT 8080

// Define the maximum number of clients that can connect to the server
#define MAX_CLIENTS 10

// Create a socket descriptor
int sockfd;

// Create an array of client sockets
int client_sockets[MAX_CLIENTS];

// Create a buffer to store the data received from the client
char buffer[1024];

// Function to handle client connections
void handle_client(int client_socket) {
    // Read the data from the client
    int n = read(client_socket, buffer, sizeof(buffer));
    
    // Check if the client has disconnected
    if (n == 0) {
        // Close the client socket
        close(client_socket);
        
        // Remove the client socket from the array of client sockets
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (client_sockets[i] == client_socket) {
                client_sockets[i] = -1;
                break;
            }
        }
        
        return;
    }
    
    // Parse the data received from the client
    char *command = strtok(buffer, " ");
    char *args = strtok(NULL, " ");
    
    // Check if the command is valid
    if (strcmp(command, "ls") == 0) {
        // Execute the ls command
        system("ls");
    } else if (strcmp(command, "pwd") == 0) {
        // Execute the pwd command
        system("pwd");
    } else if (strcmp(command, "cd") == 0) {
        // Execute the cd command
        system("cd");
    } else {
        // Send an error message to the client
        write(client_socket, "Invalid command", strlen("Invalid command"));
    }
    
    // Close the client socket
    close(client_socket);
}

// Main function
int main() {
    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    
    // Check if the socket was created successfully
    if (sockfd == -1) {
        perror("Error creating socket");
        exit(1);
    }
    
    // Define the server address
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    
    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("Error binding socket");
        exit(1);
    }
    
    // Listen for incoming connections
    if (listen(sockfd, MAX_CLIENTS) == -1) {
        perror("Error listening for connections");
        exit(1);
    }
    
    // Accept incoming connections
    while (1) {
        // Accept a connection from a client
        int client_socket = accept(sockfd, NULL, NULL);
        
        // Check if the client socket was created successfully
        if (client_socket == -1) {
            perror("Error accepting connection");
            continue;
        }
        
        // Add the client socket to the array of client sockets
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (client_sockets[i] == -1) {
                client_sockets[i] = client_socket;
                break;
            }
        }
        
        // Create a thread to handle the client connection
        pthread_t thread;
        pthread_create(&thread, NULL, (void *)handle_client, (void *)client_socket);
    }
    
    // Close the socket
    close(sockfd);
    
    return 0;
}