//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: artistic
#include <stdio.h> 
#include <stdlib.h> 
#include <errno.h> 
#include <string.h> 
#include <sys/types.h> 
#include <netinet/in.h> 
#include <sys/socket.h> 
#include <sys/wait.h> 
#include <arpa/inet.h> 
#include <unistd.h>

#define PORT 8080 
#define MAXLINE 1024 

// Function to handle child processes 
void childProcess(int sockfd) 
{ 
    int n; 
    char buffer[MAXLINE]; 
    // Infinite loop for child process 
    for (;;) { 
        bzero(buffer, MAXLINE); 
        // Read the message from client 
        read(sockfd, buffer, sizeof(buffer)); 
        // Print the message received from client 
        printf("From client: %s\t To client : ", buffer); 
        bzero(buffer, MAXLINE); 
        n = 0; 
        // Keep reading from stdin until we get a new line 
        while ((buffer[n++] = getchar()) != '\n') 
            ; 
        // Write the new string to client 
        write(sockfd, buffer, sizeof(buffer)); 
        // If client sends "Exit" then server exits and chat ends 
        if (strncmp("exit", buffer, 4) == 0) { 
            printf("Client Exit....\n"); 
            break; 
        } 
    } 
} 

// Function for the main Server 
int main() 
{ 
    int listenfd, connfd, pid; 
    struct sockaddr_in servaddr, cliaddr; 
    // Create a TCP socket 
    // Notice the use of SOCK_STREAM for TCP packets 
    listenfd = socket(AF_INET, SOCK_STREAM, 0); 
    bzero(&servaddr, sizeof(servaddr)); 
    // Assign IP address and port number to the server 
    servaddr.sin_family = AF_INET; 
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY); 
    servaddr.sin_port = htons(PORT); 
    // Binding newly created socket to given IP and verification 
    bind(listenfd, (struct sockaddr*)&servaddr, sizeof(servaddr)); 
    // Now server is ready to listen and verification 
    listen(listenfd, 10); 
    // Accept the data packet from client and verification 
    for (;;) { 
        socklen_t len = sizeof(cliaddr); 
        connfd = accept(listenfd, (struct sockaddr*)&cliaddr, &len); 
        if (connfd < 0) { 
            perror("server accept failed..."); 
            exit(0); 
        } 
        printf("~~~~~~~~~~~Server started succesfully~~~~~~~~~~~\n"); 
        // Create child process 
        if ((pid = fork()) == 0) { 
            // This is the client process 
            close(listenfd); 
            childProcess(connfd); 
            exit(0); 
        } 
        // This is the parent process 
        close(connfd); 
    } 
}