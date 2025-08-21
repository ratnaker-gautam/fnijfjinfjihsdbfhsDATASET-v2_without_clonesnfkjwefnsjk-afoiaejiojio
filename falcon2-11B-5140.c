//Falcon2-11B DATASET v1.0 Category: Building a POP3 Client ; Style: artistic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main()
{
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }
    
    // Set up the server address
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(110);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    
    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error connecting to server");
        exit(1);
    }
    
    // Send the POP3 command
    char command[] = "USER john\r\n";
    if (send(sockfd, command, strlen(command), 0) < 0) {
        perror("Error sending command");
        exit(1);
    }
    
    // Read the response
    char response[100];
    if (recv(sockfd, response, sizeof(response), 0) < 0) {
        perror("Error receiving response");
        exit(1);
    }
    
    // Print the response
    printf("Response: %s\n", response);
    
    // Close the socket
    close(sockfd);
    
    return 0;
}