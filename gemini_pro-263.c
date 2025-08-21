//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SERVER_PORT 110
#define SERVER_IP "127.0.0.1"
#define MAX_BUFFER_SIZE 1024

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[MAX_BUFFER_SIZE];
    char command[MAX_BUFFER_SIZE];
    int received_bytes;

    // Create a socket for TCP communication
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("Error connecting to server");
        exit(EXIT_FAILURE);
    }

    // Receive the welcome message from the server
    received_bytes = recv(sockfd, buffer, MAX_BUFFER_SIZE, 0);
    if (received_bytes == -1) {
        perror("Error receiving welcome message");
        exit(EXIT_FAILURE);
    }
    printf("Welcome message from server: %s\n", buffer);

    // Enter the main loop for sending commands and receiving responses
    while (1) {
        printf("Enter a POP3 command: ");
        fgets(command, MAX_BUFFER_SIZE, stdin);

        // Send the command to the server
        if (send(sockfd, command, strlen(command), 0) == -1) {
            perror("Error sending command");
            exit(EXIT_FAILURE);
        }

        // Receive the response from the server
        received_bytes = recv(sockfd, buffer, MAX_BUFFER_SIZE, 0);
        if (received_bytes == -1) {
            perror("Error receiving response");
            exit(EXIT_FAILURE);
        }

        // Print the response
        printf("Response from server: %s\n", buffer);

        // Check if the command was QUIT
        if (strcmp(command, "QUIT\r\n") == 0) {
            break;
        }
    }

    // Close the socket
    close(sockfd);

    return 0;
}