//Falcon2-11B DATASET v1.0 Category: Building a SMTP Client ; Style: puzzling
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define MAX_LINE_LENGTH 80
#define MAX_MESSAGE_LENGTH 1024

int main() {
    // Create a socket
    int sockfd;
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }
    
    // Create an address structure
    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(25);
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    
    // Assign the address to the socket
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }
    
    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }
    
    // Accept a connection
    int client_fd;
    if ((client_fd = accept(sockfd, NULL, NULL)) < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }
    
    // Read the message from the client
    char message[MAX_MESSAGE_LENGTH];
    if (read(client_fd, message, sizeof(message)) < 0) {
        perror("read failed");
        exit(EXIT_FAILURE);
    }
    
    // Send the message to the server
    if (write(sockfd, message, sizeof(message)) < 0) {
        perror("write failed");
        exit(EXIT_FAILURE);
    }
    
    // Close the socket
    close(client_fd);
    close(sockfd);
    
    return 0;
}