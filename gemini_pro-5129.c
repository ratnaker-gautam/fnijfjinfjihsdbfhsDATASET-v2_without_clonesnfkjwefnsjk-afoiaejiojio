//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8000

// Function to send a message to the server
void send_message(int sockfd)
{
    char buffer[1024];

    // Get the message from the user
    printf("Enter your message: ");
    fgets(buffer, sizeof(buffer), stdin);

    // Send the message to the server
    send(sockfd, buffer, strlen(buffer), 0);
}

// Function to receive a message from the server
void receive_message(int sockfd)
{
    char buffer[1024];

    // Receive the message from the server
    recv(sockfd, buffer, sizeof(buffer), 0);

    // Print the message to the user
    printf("Server: %s\n", buffer);
}

int main()
{
    int sockfd, newsockfd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Set the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for incoming connections
    listen(sockfd, 5);

    // Accept an incoming connection
    client_len = sizeof(client_addr);
    newsockfd = accept(sockfd, (struct sockaddr *) &client_addr, &client_len);
    if (newsockfd < 0) {
        perror("Error accepting connection");
        exit(1);
    }

    // Send a welcome message to the client
    send(newsockfd, "Welcome to the medieval server!\n", strlen("Welcome to the medieval server!\n"), 0);

    // Loop forever, sending and receiving messages from the client
    while (1) {
        // Send a message to the client
        send_message(newsockfd);

        // Receive a message from the client
        receive_message(newsockfd);
    }

    // Close the socket
    close(sockfd);
    close(newsockfd);

    return 0;
}