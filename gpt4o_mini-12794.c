//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void chat(int sockfd) {
    char buffer[BUFFER_SIZE];
    int n;

    while (1) {
        bzero(buffer, BUFFER_SIZE);
        
        // Read message from client
        printf("Client: ");
        fgets(buffer, BUFFER_SIZE, stdin);
        write(sockfd, buffer, strlen(buffer));
        
        // Listen for server's response
        bzero(buffer, BUFFER_SIZE);
        read(sockfd, buffer, sizeof(buffer));
        printf("Server: %s", buffer);
        
        if (strncmp("exit", buffer, 4) == 0) {
            printf("Client Exiting...\n");
            break;
        }
    }
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("Cannot create socket");
        exit(1);
    }
    printf("Socket created successfully.\n");

    // Server address structure
    bzero(&server_addr, sizeof(server_addr));
    server_addr.sin_family = AF_INET;  // IPv4
    server_addr.sin_addr.s_addr = INADDR_ANY;  // localhost
    server_addr.sin_port = htons(PORT);  

    // Bind socket
    if (bind(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) != 0) {
        perror("Bind failed");
        close(sockfd);
        exit(1);
    }
    printf("Bind successful.\n");

    // Listen for incoming connections
    if (listen(sockfd, 5) != 0) {
        perror("Listen failed");
        close(sockfd);
        exit(1);
    }
    printf("Listening on port %d...\n", PORT);

    int connfd;
    struct sockaddr_in client_addr;
    socklen_t len = sizeof(client_addr);
    
    // Accept a connection from a client
    connfd = accept(sockfd, (struct sockaddr*)&client_addr, &len);
    if (connfd < 0) {
        perror("Accept failed");
        close(sockfd);
        exit(1);
    }
    printf("Client connected.\n");

    // Start chat
    chat(connfd);

    // Close sockets
    close(connfd);
    close(sockfd);
    return 0;
}