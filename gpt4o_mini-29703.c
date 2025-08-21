//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: Romeo and Juliet
// server.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void error_handling(const char *message) {
    perror(message);
    exit(1);
}

void poetic_response(int client_socket) {
    char *response = "O Romeo, wherefore art thou Romeo? Speak your heart's desire.";
    send(client_socket, response, strlen(response), 0);
}

int main() {
    int server_fd, client_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        error_handling("Socket failed");
    }
    
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        error_handling("Set socket options failed");
    }
    
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        error_handling("Bind failed");
    }
    if (listen(server_fd, 5) < 0) {
        error_handling("Listen failed");
    }
    
    printf("Capulet Family Server is listening...\n");
    
    while (1) {
        if ((client_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            error_handling("Accept failed");
        }
        
        char buffer[BUFFER_SIZE] = {0};
        read(client_socket, buffer, BUFFER_SIZE);
        printf("Received from Romeo: %s\n", buffer);
        
        poetic_response(client_socket);
        close(client_socket);
    }
    
    return 0;
}