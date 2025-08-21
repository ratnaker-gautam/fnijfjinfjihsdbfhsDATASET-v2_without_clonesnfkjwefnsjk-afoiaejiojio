//GEMINI-pro DATASET v1.0 Category: Networking ; Style: active
#include <sys/socket.h>
#include <stdio.h>
#include <arpa/inet.h>  
#include <unistd.h>  
#include <stdlib.h>  
#include <string.h>  

#define PORT 8080  
#define MAXLINE 1024  

// Driver function  
int main() {  
    int sockfd;  
    char buffer[MAXLINE];  
    char *hello = "Hello from server";  
    struct sockaddr_in servaddr, cliaddr;  

    // Create a socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);  
    if (sockfd < 0) {  
        perror("socket creation failed");  
        exit(EXIT_FAILURE);  
    }  

    memset(&servaddr, 0, sizeof(servaddr));  
    memset(&cliaddr, 0, sizeof(cliaddr));  

    // Set server address
    servaddr.sin_family = AF_INET;  
    servaddr.sin_addr.s_addr = INADDR_ANY;  
    servaddr.sin_port = htons(PORT);  

    // Bind the socket with the server address
    if (bind(sockfd, (const struct sockaddr *)&servaddr,  
        sizeof(servaddr)) < 0)  
    {  
        perror("bind failed");  
        exit(EXIT_FAILURE);  
    }  

    while (1) {  
        int len, n;  

        len = sizeof(cliaddr);  

        // Receive a message from client
        n = recvfrom(sockfd, (char *)buffer, MAXLINE,  
            MSG_WAITALL, ( struct sockaddr *) &cliaddr,  
            &len);  

        if (n < 0) {  
            perror("recvfrom failed");  
            exit(EXIT_FAILURE);  
        }  

        // Send response to client
        sendto(sockfd, (const char *)hello, strlen(hello),  
            MSG_CONFIRM, (const struct sockaddr *) &cliaddr,  
            len);  
        printf("Hello message sent.\n");  
    }  

    return 0;  
}