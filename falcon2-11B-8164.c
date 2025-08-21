//Falcon2-11B DATASET v1.0 Category: Building a FTP Client ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 21

int main(int argc, char *argv[])
{
    if(argc!= 2)
    {
        printf("Usage: %s <hostname>\n", argv[0]);
        return 1;
    }
    
    struct sockaddr_in address;
    int sockfd, n;
    char buffer[256];
    char command[256];
    
    if((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
    {
        perror("ERROR opening socket");
        exit(EXIT_FAILURE);
    }
    
    address.sin_family = AF_INET;
    address.sin_port = htons(PORT);
    
    if(inet_pton(AF_INET, argv[1], &(address.sin_addr)) <= 0)
    {
        perror("ERROR converting hostname to address");
        exit(EXIT_FAILURE);
    }
    
    if(connect(sockfd, (struct sockaddr*)&address, sizeof(address)) < 0)
    {
        perror("ERROR connecting");
        exit(EXIT_FAILURE);
    }
    
    printf("Connected to %s\n", argv[1]);
    
    while(1)
    {
        printf("FTP> ");
        fgets(command, sizeof(command), stdin);
        
        n = write(sockfd, command, strlen(command));
        if(n < 0)
        {
            perror("ERROR writing to socket");
            exit(EXIT_FAILURE);
        }
        
        n = read(sockfd, buffer, sizeof(buffer));
        if(n < 0)
        {
            perror("ERROR reading from socket");
            exit(EXIT_FAILURE);
        }
        
        printf("%s\n", buffer);
    }
    
    return 0;
}