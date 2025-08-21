//Falcon-180B DATASET v1.0 Category: Networking ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define TRUE 1
#define FALSE 0
#define BUF_SIZE 1024

// Function to print error messages
void print_error(char* msg) {
    perror(msg);
    exit(1);
}

int main() {
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;
    char buffer[BUF_SIZE];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == 0) {
        print_error("Error: Failed to create socket");
    }

    // Set up server address structure
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    // Bind socket to server address
    if (bind(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        print_error("Error: Failed to bind socket");
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        print_error("Error: Failed to listen on socket");
    }

    while (TRUE) {
        // Accept incoming connection
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr*)&cli_addr, &clilen);
        if (newsockfd < 0) {
            print_error("Error: Failed to accept connection");
        }

        printf("New connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        // Send welcome message to client
        send(newsockfd, "Welcome to the server!\n", strlen("Welcome to the server!\n"), 0);

        // Receive data from client
        while (TRUE) {
            bzero(buffer, BUF_SIZE);
            int bytes_received = recv(newsockfd, buffer, BUF_SIZE, 0);
            if (bytes_received <= 0) {
                break;
            }
            printf("Received message: %s\n", buffer);
        }

        // Close connection
        close(newsockfd);
    }

    return 0;
}