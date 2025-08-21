//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

void error_handling(char *message) {
    perror(message);
    exit(1);
}

int main() {
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFFER_SIZE];
    int addrlen, n;
    
    portno = 8080;
    
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) error_handling("socket failed");
    
    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);
    
    if (bind(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0)
        error_handling("bind failed");
    
    listen(sockfd, 5);
    
    addrlen = sizeof(cli_addr);
    
    while(1) {
        newsockfd = accept(sockfd, (struct sockaddr*)&cli_addr, (socklen_t*)&addrlen);
        if (newsockfd < 0) error_handling("accept failed");
        
        printf("New connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));
        
        while(1) {
            bzero(buffer, BUFFER_SIZE);
            n = recv(newsockfd, buffer, BUFFER_SIZE, 0);
            if (n < 0) error_handling("recv failed");
            if (n == 0) break;
            
            printf("Received message: %s\n", buffer);
            
            send(newsockfd, buffer, BUFFER_SIZE, 0);
        }
        
        close(newsockfd);
    }
    
    return 0;
}