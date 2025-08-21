//Gemma-7B DATASET v1.0 Category: Email Client ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <netdb.h>

#define MAX_BUFFER_SIZE 1024

int main() {
    // Define socket and client structure
    int sockfd, newsockfd;
    struct sockaddr_in client_addr;
    struct stat sb;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));
    if (sockfd < 0) {
        perror("Error creating socket");
        return 1;
    }

    // Bind socket to specific port
    client_addr.sin_port = htons(50001);
    if (bind(sockfd, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0) {
        perror("Error binding socket");
        return 1;
    }

    // Listen for client connections
    newsockfd = accept(sockfd, NULL, NULL);
    if (newsockfd < 0) {
        perror("Error accepting connection");
        return 1;
    }

    // Send and receive messages
    char buffer[MAX_BUFFER_SIZE];
    int bytes_read, bytes_sent;
    while (1) {
        // Receive message from client
        bytes_read = recv(newsockfd, buffer, MAX_BUFFER_SIZE, 0);
        if (bytes_read > 0) {
            // Print message from client
            printf("Client: %s\n", buffer);
        } else if (bytes_read == 0) {
            // Client disconnected
            printf("Client disconnected\n");
            break;
        } else {
            perror("Error receiving message");
            break;
        }

        // Send message to client
        printf("Enter your message: ");
        fgets(buffer, MAX_BUFFER_SIZE, stdin);
        bytes_sent = send(newsockfd, buffer, strlen(buffer) + 1, 0);
        if (bytes_sent < 0) {
            perror("Error sending message");
            break;
        }
    }

    // Close socket
    close(sockfd);
    close(newsockfd);

    return 0;
}