//Gemma-7B DATASET v1.0 Category: Building a SMTP Client ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[MAX_BUFFER_SIZE];
    char message[MAX_BUFFER_SIZE];

    // Connect to the SMTP server
    sockfd = socket(AF_INET, SOCK_STREAM, htons(25));
    if (sockfd < 0)
    {
        perror("Error connecting to the server");
        exit(1);
    }

    // Create the server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(25);
    server_addr.sin_addr.s_addr = inet_addr("localhost");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error connecting to the server");
        exit(1);
    }

    // Send the message
    printf("Enter your message: ");
    fgets(message, MAX_BUFFER_SIZE, stdin);

    // Send the message to the server
    if (send(sockfd, message, strlen(message) + 1, 0) < 0)
    {
        perror("Error sending the message");
        exit(1);
    }

    // Receive the server's response
    if (recv(sockfd, buffer, MAX_BUFFER_SIZE, 0) < 0)
    {
        perror("Error receiving the server's response");
        exit(1);
    }

    // Print the server's response
    printf("Server's response: %s\n", buffer);

    // Close the socket
    close(sockfd);

    return 0;
}