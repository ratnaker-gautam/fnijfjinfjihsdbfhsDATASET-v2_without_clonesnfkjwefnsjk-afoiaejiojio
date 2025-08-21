//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    // Create a socket
    int sockfd;
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }
    
    // Set up server address and port
    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(12345);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    
    // Bind socket to address
    if (bind(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }
    
    // Listen for incoming connections
    listen(sockfd, 5);
    
    // Accept a new connection
    int new_fd;
    struct sockaddr_in client_addr;
    socklen_t addr_len = sizeof(client_addr);
    if ((new_fd = accept(sockfd, (struct sockaddr*)&client_addr, &addr_len)) < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }
    
    // Read number from client
    char buffer[256];
    int num = 0;
    while (num == 0) {
        if (read(new_fd, buffer, sizeof(buffer)) <= 0) {
            perror("read failed");
            exit(EXIT_FAILURE);
        }
        num = atoi(buffer);
    }
    
    // Echo number back to client
    char echo_buffer[256];
    sprintf(echo_buffer, "Echoing back %d", num);
    if (write(new_fd, echo_buffer, strlen(echo_buffer))!= strlen(echo_buffer)) {
        perror("write failed");
        exit(EXIT_FAILURE);
    }
    
    // Close socket
    close(new_fd);
    
    // Clean up
    close(sockfd);
    
    return 0;
}