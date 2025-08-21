//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>

#define PORT 8080

// Define a structure to store user information
typedef struct User {
    char name[20];
    char email[50];
    char password[20];
} User;

// Function to handle client connections
void handleClient(int sockfd) {
    // Allocate memory for the user structure
    User *user = malloc(sizeof(User));

    // Receive user information
    recv(sockfd, user, sizeof(User), 0);

    // Print user information
    printf("Name: %s\n", user->name);
    printf("Email: %s\n", user->email);
    printf("Password: %s\n", user->password);

    // Free the memory allocated for the user structure
    free(user);

    // Close the client socket
    close(sockfd);
}

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));

    // Bind the socket to a port
    struct sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    bind(sockfd, (struct sockaddr *)&serverAddr, sizeof(serverAddr));

    // Listen for client connections
    for (;;) {
        // Accept a client connection
        int clientfd = accept(sockfd, NULL, NULL);

        // Handle the client connection
        handleClient(clientfd);
    }

    // Close the socket
    close(sockfd);

    return 0;
}