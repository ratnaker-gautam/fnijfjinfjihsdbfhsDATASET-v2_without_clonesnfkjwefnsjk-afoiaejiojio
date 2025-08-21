//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/time.h>
#include <time.h>

#define PORT 8080
#define MAXLINE 100

int main(int argc, char *argv[]) {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("ERROR opening socket");
        exit(EXIT_FAILURE);
    }
    
    // Create an address struct
    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);
    
    // Bind the address to the socket
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1) {
        perror("ERROR on binding");
        exit(EXIT_FAILURE);
    }
    
    // Listen for incoming connections
    if (listen(sockfd, 5) == -1) {
        perror("ERROR on listen");
        exit(EXIT_FAILURE);
    }
    
    printf("Listening on port %d\n", PORT);
    
    // Accept a connection
    struct sockaddr_in cli_addr;
    socklen_t clilen = sizeof(cli_addr);
    int cli_fd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (cli_fd == -1) {
        perror("ERROR on accept");
        exit(EXIT_FAILURE);
    }
    
    printf("Connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));
    
    // Receive data from the client
    char buffer[MAXLINE];
    memset(buffer, '\0', MAXLINE);
    int n = recv(cli_fd, buffer, MAXLINE, 0);
    if (n == -1) {
        perror("ERROR receiving data");
        exit(EXIT_FAILURE);
    }
    
    // Send a response to the client
    memset(buffer, '\0', MAXLINE);
    sprintf(buffer, "Received: %s\n", buffer);
    send(cli_fd, buffer, strlen(buffer), 0);
    
    // Close the socket
    close(sockfd);
    close(cli_fd);
    
    return 0;
}