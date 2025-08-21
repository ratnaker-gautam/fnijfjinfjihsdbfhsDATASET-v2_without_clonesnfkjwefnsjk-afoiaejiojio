//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main() {
    // Create a socket
    int sockfd;
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("ERROR opening socket");
        exit(EXIT_FAILURE);
    }
    
    // Assign the socket to the address 0.0.0.0 and port 8080
    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = htonl(INADDR_ANY);
    server.sin_port = htons(8080);
    
    // Bind the socket to the address and port
    bind(sockfd, (struct sockaddr*)&server, sizeof(server));
    
    // Listen for incoming connections
    listen(sockfd, 3);
    
    printf("Listening on port 8080\n");
    
    // Accept an incoming connection
    int new_fd = accept(sockfd, NULL, NULL);
    if (new_fd == -1) {
        perror("ERROR accepting connection");
        exit(EXIT_FAILURE);
    }
    
    char buffer[256];
    while (1) {
        // Read from the client
        int numBytes = read(new_fd, buffer, sizeof(buffer));
        if (numBytes == -1) {
            perror("ERROR reading from socket");
            exit(EXIT_FAILURE);
        }
        
        // Print the message to the console
        printf("%s\n", buffer);
        
        // Send a response to the client
        char response[256];
        sprintf(response, "Thank you for your message, %s!\n", buffer);
        write(new_fd, response, strlen(response));
    }
    
    return 0;
}