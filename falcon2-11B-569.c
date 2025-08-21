//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <signal.h>

#define PORT 8080

// Server structure
struct server {
    int sockfd;
    char buffer[1024];
};

// Signal handler for SIGINT
void handle_sigint(int sig) {
    printf("\nBye, bye!\n");
    exit(0);
}

// Signal handler for SIGPIPE
void handle_sigpipe(int sig) {
    printf("\nOops, something went wrong!\n");
    exit(0);
}

int main() {
    // Create a new signal handler for SIGINT
    signal(SIGINT, handle_sigint);
    
    // Create a new signal handler for SIGPIPE
    signal(SIGPIPE, handle_sigpipe);
    
    // Initialize the server structure
    struct server server = {0};
    
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }
    
    // Fill in the server structure
    server.sockfd = sockfd;
    
    // Set the socket to be reusable
    int reuse = 1;
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse));
    
    // Fill in the server address structure
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    
    // Bind the socket
    int bind_result = bind(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr));
    if (bind_result < 0) {
        perror("bind");
        exit(1);
    }
    
    // Listen for incoming connections
    int listen_result = listen(sockfd, 1);
    if (listen_result < 0) {
        perror("listen");
        exit(1);
    }
    
    // Accept incoming connections
    int client_sockfd;
    while ((client_sockfd = accept(sockfd, NULL, NULL))!= -1) {
        // Allocate space for the client's address
        struct sockaddr_in client_addr;
        memset(&client_addr, 0, sizeof(client_addr));
        socklen_t addr_len = sizeof(client_addr);
        
        // Get the client's address
        if (getsockname(client_sockfd, (struct sockaddr *) &client_addr, &addr_len) < 0) {
            perror("getsockname");
            continue;
        }
        
        // Read the client's message
        ssize_t msg_len = recv(client_sockfd, server.buffer, sizeof(server.buffer), 0);
        if (msg_len < 0) {
            perror("recv");
            continue;
        }
        
        // Send a response to the client
        char response[msg_len + 1];
        memset(response, 0, sizeof(response));
        snprintf(response, sizeof(response), "Received message: %s", server.buffer);
        send(client_sockfd, response, strlen(response), 0);
        
        // Close the client's socket
        close(client_sockfd);
    }
    
    // Clean up the server structure
    server.sockfd = -1;
    
    // Close the socket
    close(sockfd);
    
    // Clean up the signal handlers
    signal(SIGINT, SIG_DFL);
    signal(SIGPIPE, SIG_DFL);
    
    return 0;
}