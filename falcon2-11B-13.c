//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

//Constants 
int PORT = 8080;

//Variables 
int sockfd; //socket file descriptor 
struct sockaddr_in servaddr; //server address structure 

//Functions 
void sendData(int sockfd, char* msg) {
    int sent = send(sockfd, msg, strlen(msg), 0);
    if (sent < 0) {
        perror("Error sending message");
        exit(EXIT_FAILURE);
    }
}

void acceptConnections() {
    socklen_t clilen = sizeof(struct sockaddr_in); 
    while(1) {
        int newsockfd = accept(sockfd, (struct sockaddr *)&servaddr, &clilen); 
        if(newsockfd < 0) {
            perror("Error accepting connection"); 
            exit(EXIT_FAILURE);
        } 
        else {
            char buffer[256]; 
            recv(newsockfd, buffer, sizeof(buffer), 0); 
            printf("Received from client: %s\n", buffer);
            sendData(newsockfd, "Hello world!"); 
            close(newsockfd); 
        } 
    } 
}

int main() {
    int opt = 1; 
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(int));
    bzero((char*) &servaddr, sizeof(servaddr)); 
    servaddr.sin_family = AF_INET; 
    servaddr.sin_addr.s_addr = INADDR_ANY; 
    servaddr.sin_port = htons(PORT); 
    sockfd = socket(AF_INET, SOCK_STREAM, 0); 
    if(sockfd < 0) { 
        perror("Error creating socket"); 
        exit(EXIT_FAILURE); 
    } 
    if(bind(sockfd, (struct sockaddr*) &servaddr, sizeof(servaddr)) < 0) { 
        perror("Error binding socket"); 
        exit(EXIT_FAILURE); 
    } 
    listen(sockfd, 5); 
    acceptConnections(); 
    close(sockfd); 
    return 0; 
}