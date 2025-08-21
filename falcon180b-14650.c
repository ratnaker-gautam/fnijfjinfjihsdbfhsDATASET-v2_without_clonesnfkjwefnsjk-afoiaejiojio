//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <errno.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10

int main() {
    int sockfd, newsockfd;
    int opt = TRUE;
    socklen_t addrlen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];
    
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }
    
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, (char *) &opt, sizeof(opt));
    
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);
    
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }
    
    listen(sockfd, BACKLOG);
    
    addrlen = sizeof(cli_addr);
    
    while (TRUE) {
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &addrlen);
        
        if (newsockfd < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }
        
        printf("Connection with %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));
        
        while (TRUE) {
            bzero(buffer, 1024);
            memset(buffer, '\0', 1024);
            
            fgets(buffer, 1024, stdin);
            
            send(newsockfd, buffer, strlen(buffer), 0);
            
            if (strncmp(buffer, "Bye", 3) == 0) {
                printf("Client %s:%d said Bye\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));
                break;
            }
        }
        
        close(newsockfd);
    }
    
    close(sockfd);
    
    return 0;
}