//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define MAX 100

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, portno, clilen, sd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];
    
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("socket failed");
        exit(0);
    }
    
    bzero(&serv_addr, sizeof(serv_addr));
    portno = 8888;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);
    
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr))<0) {
        printf("bind failed");
        exit(0);
    }
    
    listen(sockfd, 5);
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (newsockfd < 0) {
        printf("accept failed");
        exit(0);
    }
    
    printf("Connection established with client\n");
    while(1) {
        bzero(buffer, MAX);
        fgets(buffer, MAX, stdin);
        send(newsockfd, buffer, strlen(buffer), 0);
        if(strcmp(buffer, "exit\n")==0) {
            break;
        }
        bzero(buffer, MAX);
        recv(newsockfd, buffer, MAX, 0);
        printf("Client message: %s\n", buffer);
    }
    
    close(newsockfd);
    close(sockfd);
    return 0;
}