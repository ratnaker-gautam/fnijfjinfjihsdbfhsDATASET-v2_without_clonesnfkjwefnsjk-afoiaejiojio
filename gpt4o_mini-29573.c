//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX 1024
#define SA struct sockaddr
#define CLIENT_COUNT 5

// Function prototypes
void handle_client(int connfd);
void fun_talking_service(int connfd);

int main() {
    int sockfd, connfd, len;
    struct sockaddr_in servaddr, cli;
    
    // Step 1: Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("Who forgot to make the socket? It's missing!");
        exit(0);
    }
    printf("Soccer ball! Socket successfully created!\n");
    
    // Step 2: Clear the server structure
    bzero(&servaddr, sizeof(servaddr));
    
    // Step 3: Assign IP, PORT
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);
    
    // Step 4: Binding the socket
    if ((bind(sockfd, (SA*)&servaddr, sizeof(servaddr))) != 0) {
        perror("Oh no! The bind failed, somebody call for backup!");
        exit(0);
    }
    printf("Bind successful! We're really sticking together now!\n");
    
    // Step 5: Listen for clients
    if ((listen(sockfd, CLIENT_COUNT)) != 0) {
        perror("Listening is not for everyone! Who's not listening?");
        exit(0);
    }
    printf("Listening for some clients... as long as they bring snacks!\n");
    
    len = sizeof(cli);
    
    // Step 6: Accepting clients
    while (1) {
        connfd = accept(sockfd, (SA*)&cli, &len);
        if (connfd < 0) {
            perror("Who invited this unexpected guest?");
            exit(0);
        }
        printf("Yay! A client has arrived! The party's on!\n");
        
        // Handling the client in a fun way
        handle_client(connfd);
        printf("Client has left... probably to go grab more snacks.\n");
    }
    
    // Close the socket
    close(sockfd);
    return 0;
}

void handle_client(int connfd) {
    // Function to handle client connection
    fun_talking_service(connfd);
    close(connfd);
}

void fun_talking_service(int connfd) {
    char buff[MAX];
    int n;
    
    while (1) {
        bzero(buff, sizeof(buff));
        n = recv(connfd, buff, sizeof(buff), 0);
        
        // Client disconnected
        if (n == 0) {
            printf("Client disconnected! Time to play 'Where's my snack?'.\n");
            break;
        }

        printf("Client says: %s", buff);
        
        snprintf(buff, sizeof(buff), "%s", "Hello, dear client! Send me more snacks or a funny joke!\n");
        send(connfd, buff, sizeof(buff), 0);
        
        printf("Sent: %s", buff);
        
        if (strncmp("exit", buff, 4) == 0) {
            printf("Client asked for exit. Are they really leaving the party?\n");
            break;
        }
    }
}