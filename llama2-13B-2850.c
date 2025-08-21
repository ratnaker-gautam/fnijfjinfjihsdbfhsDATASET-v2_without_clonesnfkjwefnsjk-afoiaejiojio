//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 25

int main() {
    int sock;
    struct sockaddr_in server;
    char buffer[256];
    char sender[100];
    char recipient[100];
    char message[256];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("connection failed");
        exit(EXIT_FAILURE);
    }

    // Print the welcome message
    printf("Welcome to the peaceful email client\n");

    // Wait for the user to enter the sender, recipient, and message
    printf("Enter the sender's email address: ");
    fgets(sender, 100, stdin);
    printf("Enter the recipient's email address: ");
    fgets(recipient, 100, stdin);
    printf("Enter the message: ");
    fgets(message, 256, stdin);

    // Create the email header
    sprintf(buffer, "From: %s\r\nTo: %s\r\nSubject: A Peaceful Email\r\n", sender, recipient);

    // Send the email
    send(sock, buffer, strlen(buffer), 0);

    // Print the success message
    printf("Email sent successfully! \n");

    // Close the socket
    close(sock);

    return 0;
}