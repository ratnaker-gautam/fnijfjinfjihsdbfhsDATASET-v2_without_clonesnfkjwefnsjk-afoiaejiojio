//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

#define SERVER_IP "127.0.0.1"
#define SERVER_PORT 8080
#define BUFFER_SIZE 1024

// Define the structure of a chat message
typedef struct {
    char sender[256];  // The name of the sender
    char message[BUFFER_SIZE];  // The message content
} ChatMessage;

// Function to handle incoming chat messages
void handle_message(ChatMessage* message) {
    // Print the sender and message
    printf("From: %s\n", message->sender);
    printf("Message: %s\n", message->message);
}

// Main function
int main() {
    // Initialize the server address and port
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);

    // Create a socket
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr*) &server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Allocate a buffer for receiving messages
    ChatMessage message;

    while (1) {
        // Receive a message from a client
        int recv_len = recvfrom(sockfd, &message, sizeof(message), 0, NULL, NULL);
        if (recv_len < 0) {
            perror("Error receiving message");
            continue;
        }

        // Handle the message
        handle_message(&message);
    }

    // Close the socket
    close(sockfd);

    return 0;
}