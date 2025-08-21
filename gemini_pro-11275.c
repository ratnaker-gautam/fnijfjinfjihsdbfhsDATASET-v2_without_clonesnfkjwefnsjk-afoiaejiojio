//GEMINI-pro DATASET v1.0 Category: Networking ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

#define PORT 8080
#define MAX_CONNECTIONS 5

// Create a new socket for communication
int create_socket() {
    int sockfd;
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(1);
    }
    return sockfd;
}

// Bind the socket to a specific IP address and port
int bind_socket(int sockfd) {
    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1) {
        perror("bind");
        exit(1);
    }
    return 0;
}

// Listen for incoming connections
int listen_for_connections(int sockfd) {
    if (listen(sockfd, MAX_CONNECTIONS) == -1) {
        perror("listen");
        exit(1);
    }
    return 0;
}

// Accept an incoming connection
int accept_connection(int sockfd) {
    int connfd;
    if ((connfd = accept(sockfd, (struct sockaddr *)NULL, NULL)) == -1) {
        perror("accept");
        exit(1);
    }
    return connfd;
}

// Send a message to a connected client
int send_message(int connfd, char *message) {
    if (send(connfd, message, strlen(message), 0) == -1) {
        perror("send");
        exit(1);
    }
    return 0;
}

// Receive a message from a connected client
int receive_message(int connfd, char *buffer, int buffer_size) {
    int n;
    if ((n = recv(connfd, buffer, buffer_size, 0)) == -1) {
        perror("recv");
        exit(1);
    }
    return n;
}

// Main function
int main() {
    int sockfd, connfd;
    char buffer[256];
    
    // Create a new socket
    sockfd = create_socket();
    
    // Bind the socket to a specific IP address and port
    bind_socket(sockfd);
    
    // Listen for incoming connections
    listen_for_connections(sockfd);
    
    // Accept an incoming connection
    connfd = accept_connection(sockfd);
    
    // Send a message to the connected client
    send_message(connfd, "Hello from the server!");
    
    // Receive a message from the connected client
    receive_message(connfd, buffer, sizeof(buffer));
    
    // Print the message received from the client
    printf("Message received from client: %s\n", buffer);
    
    // Close the connection with the client
    close(connfd);
    
    // Close the server socket
    close(sockfd);
    
    return 0;
}