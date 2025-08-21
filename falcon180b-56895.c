//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

void handle_request(int client_socket) {
    char request[BUFFER_SIZE];
    bzero(request, BUFFER_SIZE);
    int bytes_received = recv(client_socket, request, BUFFER_SIZE, 0);
    
    if (bytes_received <= 0) {
        printf("Client disconnected\n");
        close(client_socket);
        return;
    }
    
    printf("Received request: %s\n", request);
    
    char* response = "HTTP/1.1 200 OK\r\nContent-Length: 0\r\n\r\n";
    send(client_socket, response, strlen(response), 0);
    
    close(client_socket);
}

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    
    if (server_socket == -1) {
        printf("Error creating socket\n");
        return 1;
    }
    
    struct sockaddr_in server_addr;
    bzero(&server_addr, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        close(server_socket);
        return 1;
    }
    
    if (listen(server_socket, 5) == -1) {
        printf("Error listening on socket\n");
        close(server_socket);
        return 1;
    }
    
    printf("Server listening on port 8080\n");
    
    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);
        
        if (client_socket == -1) {
            printf("Error accepting connection\n");
            continue;
        }
        
        printf("New client connected\n");
        handle_request(client_socket);
    }
    
    close(server_socket);
    return 0;
}