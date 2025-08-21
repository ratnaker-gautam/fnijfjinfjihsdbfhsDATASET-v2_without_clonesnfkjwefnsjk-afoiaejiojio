//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX 100

int main() {
    int sockfd, newsockfd, clilen, i, valread, sd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];
    
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }
    
    puts("socket created");
    
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);
    
    if (bind(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }
    
    puts("bind done");
    
    if (listen(sockfd, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }
    
    puts("listening...");
    
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr*)&cli_addr, &clilen);
    if (newsockfd < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }
    
    puts("client connected");
    
    while(1) {
        bzero(buffer, MAX);
        sd = read(newsockfd, buffer, MAX);
        if(sd == 0) {
            puts("client disconnected");
            close(newsockfd);
            break;
        }
        buffer[sd] = '\0';
        printf("client message: %s\n", buffer);
        
        for(i=0;i<sd;i++) {
            if(buffer[i] == 'a' || buffer[i] == 'A') {
                sprintf(buffer, "You sent the letter 'a'");
            }
            else if(buffer[i] == 'b' || buffer[i] == 'B') {
                sprintf(buffer, "You sent the letter 'b'");
            }
            else {
                sprintf(buffer, "You sent the letter '%c'", buffer[i]);
            }
        }
        valread = write(newsockfd, buffer, strlen(buffer));
        if(valread == -1) {
            perror("write");
            exit(EXIT_FAILURE);
        }
    }
    
    close(newsockfd);
    close(sockfd);
    return 0;
}