//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int server_socket, client_socket[MAX_CLIENTS], max_socket;
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    char buffer[BUFFER_SIZE];
    int addrlen, client_len;
    int opt = 1;
    
    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }
    
    // Set options on the socket
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }
    
    // Initialize server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    
    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }
    
    // Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }
    
    printf("Server is listening on port %d\n", PORT);
    
    // Accept a connection
    addrlen = sizeof(client_addr[0]);
    if ((client_socket[0] = accept(server_socket, (struct sockaddr *)&client_addr[0], (socklen_t*)&addrlen)) < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }
    
    printf("Connection accepted\n");
    
    // Receive data from client
    if (recv(client_socket[0], buffer, BUFFER_SIZE, 0) <= 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    
    printf("Received data: %s\n", buffer);
    
    // Send data to client
    strcpy(buffer, "Hello from the server!");
    if (send(client_socket[0], buffer, strlen(buffer), 0) <= 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }
    
    printf("Data sent to client\n");
    
    // Close connection
    close(client_socket[0]);
    
    return 0;
}