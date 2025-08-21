//Falcon2-11B DATASET v1.0 Category: Traffic Light Controller ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define colors for traffic lights
#define RED 1
#define YELLOW 2
#define GREEN 3

// Define sockets for communication
int server_socket, client_socket;

// Define function prototypes
void handle_client(int);

// Main function
int main(int argc, char *argv[]) {
    // Create server socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    
    // Set up server socket
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(5000);
    server_address.sin_addr.s_addr = INADDR_ANY;
    
    bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address));
    
    // Listen for client connections
    listen(server_socket, 5);
    
    // Accept client connection
    client_socket = accept(server_socket, NULL, NULL);
    
    // Handle client connection
    handle_client(client_socket);
    
    // Close server socket
    close(server_socket);
    
    // Close client socket
    close(client_socket);
    
    // Exit program
    exit(0);
}

// Function to handle client connection
void handle_client(int client_socket) {
    // Read client message
    char buffer[256];
    read(client_socket, buffer, 256);
    
    // Parse client message
    char *color = strtok(buffer, " ");
    
    // Switch on color
    if (strcmp(color, "red") == 0) {
        printf("Traffic light is now red.\n");
    } else if (strcmp(color, "yellow") == 0) {
        printf("Traffic light is now yellow.\n");
    } else if (strcmp(color, "green") == 0) {
        printf("Traffic light is now green.\n");
    } else {
        printf("Invalid color: %s\n", color);
    }
    
    // Close client socket
    close(client_socket);
}