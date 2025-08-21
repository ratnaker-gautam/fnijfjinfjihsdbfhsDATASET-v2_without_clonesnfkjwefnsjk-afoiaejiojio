//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <string.h>
#include <unistd.h>

int main() {
    int sock, client_sock, c, read_size;
    struct sockaddr_in server, client;
    
    char client_message[2000];
    
    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }
    
    // Prepare the sockaddr_in structure
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(8888);
    
    // Bind the socket to the sockaddr_in structure
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Bind failed");
        exit(1);
    }
    
    // Listen for incoming connections
    if (listen(sock, 5) < 0) {
        perror("Listen failed");
        exit(1);
    }
    
    // Accept an incoming connection
    c = sizeof(struct sockaddr_in);
    client_sock = accept(sock, (struct sockaddr *)&client, (socklen_t *)&c);
    if (client_sock < 0) {
        perror("Accept failed");
        exit(1);
    }
    
    // Receive a message from the client
    while ((read_size = recv(client_sock, client_message, 2000, 0)) > 0) {
        // Send a response to the client
        write(client_sock, client_message, strlen(client_message));
    }
    
    if (read_size == 0) {
        printf("Client disconnected\n");
    } else if (read_size < 0) {
        perror("Receive failed");
    }
    
    // Close the socket
    close(client_sock);
    close(sock);
    
    return 0;
}