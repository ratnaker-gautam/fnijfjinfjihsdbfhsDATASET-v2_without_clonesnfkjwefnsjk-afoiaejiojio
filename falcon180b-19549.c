//Falcon-180B DATASET v1.0 Category: Chat server ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define TRUE   1
#define FALSE  0
#define PORT 8888

// Function to print error message and exit
void error(const char* msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

// Function to handle a client request
void handle_client(int client_socket) {
    char buffer[1024];
    while(TRUE) {
        memset(buffer, 0, sizeof(buffer));
        int bytes_received = recv(client_socket, buffer, sizeof(buffer), 0);
        if(bytes_received <= 0) {
            close(client_socket);
            break;
        }
        printf("Client %d sent: %s\n", client_socket, buffer);
    }
}

// Main function to start the chat server
int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    
    // Create socket
    if((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        error("Error creating socket");
    }
    
    // Set up server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    
    // Bind socket to address
    if(bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        error("Error binding socket");
    }
    
    // Listen for incoming connections
    if(listen(server_socket, 5) < 0) {
        error("Error listening on socket");
    }
    
    printf("Chat server started on port %d\n", PORT);
    
    while(TRUE) {
        // Accept incoming connection
        socklen_t addr_size = sizeof(client_addr);
        if((client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &addr_size)) < 0) {
            error("Error accepting connection");
        }
        printf("Client %d connected\n", client_socket);
        
        // Create thread to handle client request
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, (void*)handle_client, (void*)&client_socket);
    }
    
    return 0;
}