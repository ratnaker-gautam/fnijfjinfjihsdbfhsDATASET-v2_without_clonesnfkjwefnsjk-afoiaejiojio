//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char* argv[])
{
    // Create a TCP socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        perror("socket failed");
        return 1;
    }
    
    // Initialize socket structure
    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);
    
    // Bind socket to a port
    if (bind(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("bind failed");
        return 1;
    }
    
    // Start listening
    listen(sockfd, 5);
    printf("Listening on port 8080...\n");
    
    // Accept incoming connections
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_fd = accept(sockfd, (struct sockaddr*)&client_addr, &client_len);
    if (client_fd < 0)
    {
        perror("accept failed");
        return 1;
    }
    
    // Receive data from client
    char buffer[1024];
    memset(buffer, 0, sizeof(buffer));
    ssize_t recv_len = recv(client_fd, buffer, sizeof(buffer), 0);
    if (recv_len < 0)
    {
        perror("recv failed");
        return 1;
    }
    else
    {
        printf("Received %ld bytes from client: %s\n", recv_len, buffer);
        
        // Send response back to client
        send(client_fd, "HTTP/1.1 200 OK\r\n\r\nHello, World!", strlen("HTTP/1.1 200 OK\r\n\r\nHello, World!") + 1, 0);
        close(client_fd);
    }
    
    // Close the server socket
    close(sockfd);
    printf("Server shutting down...\n");
    return 0;
}