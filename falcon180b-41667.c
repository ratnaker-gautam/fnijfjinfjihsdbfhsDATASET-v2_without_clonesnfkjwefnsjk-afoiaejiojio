//Falcon-180B DATASET v1.0 Category: Networking ; Style: ultraprecise
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<netdb.h>
#include<fcntl.h>
#include<errno.h>
#include<ctype.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define BUFFERSIZE 1024

struct sockaddr_in serveraddr, clientaddr;
int sockfd, newsockfd, addrlen;
char buffer[BUFFERSIZE];

void error_handling(char* message) {
    perror(message);
    exit(0);
}

int main() {
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if(sockfd == 0)
        error_handling("socket failed");
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_addr.s_addr = INADDR_ANY;
    serveraddr.sin_port = htons(PORT);
    if(bind(sockfd, (struct sockaddr*)&serveraddr, sizeof(serveraddr)) < 0)
        error_handling("bind failed");
    if(listen(sockfd, BACKLOG) < 0)
        error_handling("listen");
    printf("Server started on port %d\n", PORT);
    while(TRUE) {
        addrlen = sizeof(clientaddr);
        newsockfd = accept(sockfd, (struct sockaddr*)&clientaddr, &addrlen);
        if(newsockfd < 0)
            error_handling("accept");
        printf("Connection from %s:%d\n", inet_ntoa(clientaddr.sin_addr), ntohs(clientaddr.sin_port));
        while(TRUE) {
            memset(buffer, 0, BUFFERSIZE);
            read(newsockfd, buffer, BUFFERSIZE);
            if(strncmp(buffer, "quit", 4) == 0) {
                close(newsockfd);
                break;
            }
            write(newsockfd, buffer, strlen(buffer));
        }
        close(newsockfd);
    }
    close(sockfd);
    return 0;
}