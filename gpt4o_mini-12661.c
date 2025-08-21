//GPT-4o-mini DATASET v1.0 Category: Chat server ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 12345
#define BUFFER_SIZE 256
#define MAX_CLIENTS 5

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void chat_with_client(int newsockfd) {
    char buffer[BUFFER_SIZE];
    int n;

    while (1) {
        bzero(buffer, BUFFER_SIZE);
        n = read(newsockfd, buffer, BUFFER_SIZE - 1);
        
        if (n <= 0) {
            printf("Client disconnected! Maybe they got bored of my jokes...\n");
            break;
        }
        
        printf("Client: %s", buffer);
        if (strncmp("exit", buffer, 4) == 0) {
            printf("Client has exited the chat. What did I do wrong?!\n");
            break;
        }
        
        printf("Server: Let me think... Ah! Here’s a joke for you: Why don't scientists trust atoms?\n");
        write(newsockfd, "Because they make up everything!\n", 34);
    }

    close(newsockfd);
}

int main() {
    int sockfd, newsockfd;
    socklen_t clilen;
    char buffer[BUFFER_SIZE];
    struct sockaddr_in serv_addr, cli_addr;
    int pid;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) 
        error("ERROR opening socket");
    
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) 
        error("ERROR on binding");
    
    listen(sockfd, MAX_CLIENTS);
    clilen = sizeof(cli_addr);
    
    printf("Chat server started! Waiting for clients to sprinkle their words...\n");

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd < 0) 
            error("ERROR on accept");

        printf("New client connected! Let the chatter begin!!\n");

        pid = fork();
        if (pid < 0) {
            error("ERROR on fork");
        }
        
        if (pid == 0) { // Child process
            close(sockfd);
            chat_with_client(newsockfd);
            exit(0);
        } else { // Parent process
            close(newsockfd);
            // Keep parent busy while children are having fun.
            printf("Parent sipping coffee while child handles the chat...\n");
        }
    }

    close(sockfd);
    return 0;  
}