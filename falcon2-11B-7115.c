//Falcon2-11B DATASET v1.0 Category: Online Examination System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Global Variables
int port = 8080;
char buffer[100];
int sockfd, newsockfd;

// Function declarations
void sendQuestion(int sockfd);
void sendAnswer(int sockfd);
void receiveAnswer(int sockfd);

// Main function
int main() {
    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    // Bind socket to port
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(port);
    if (bind(sockfd, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
        perror("Error binding socket");
        exit(EXIT_FAILURE);
    }

    // Listen for connections
    listen(sockfd, 5);

    while (1) {
        // Accept connection from client
        newsockfd = accept(sockfd, NULL, NULL);
        if (newsockfd < 0) {
            perror("Error accepting connection");
            exit(EXIT_FAILURE);
        }

        // Receive question from client
        sendQuestion(newsockfd);
        receiveAnswer(newsockfd);

        // Close connection
        close(newsockfd);
    }

    return 0;
}

// Function to send question to client
void sendQuestion(int sockfd) {
    printf("Enter the question: ");
    fgets(buffer, sizeof(buffer), stdin);

    // Send question to client
    send(sockfd, buffer, strlen(buffer), 0);
}

// Function to send answer from client
void sendAnswer(int sockfd) {
    printf("Enter the answer: ");
    fgets(buffer, sizeof(buffer), stdin);

    // Send answer to client
    send(sockfd, buffer, strlen(buffer), 0);
}

// Function to receive answer from client
void receiveAnswer(int sockfd) {
    int bytes_recv = recv(sockfd, buffer, sizeof(buffer), 0);
    if (bytes_recv < 0) {
        perror("Error receiving answer");
        exit(EXIT_FAILURE);
    }

    // Print received answer
    printf("Received answer: %s\n", buffer);
}