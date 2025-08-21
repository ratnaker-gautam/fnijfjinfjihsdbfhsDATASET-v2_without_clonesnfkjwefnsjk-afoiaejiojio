//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <ctype.h>

#define PORT 1024
#define MAX_EMAIL_SIZE 10000

int main() {
    int sock;
    struct sockaddr_in serverAddr;
    char email[MAX_EMAIL_SIZE];
    char response[MAX_EMAIL_SIZE];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("Error creating socket");
        return 1;
    }

    // Set up the server address
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(sock, (struct sockaddr *) &serverAddr, sizeof(serverAddr)) == -1) {
        perror("Error connecting to server");
        return 1;
    }

    // Get the email from the user
    printf("Enter your email: ");
    fgets(email, MAX_EMAIL_SIZE, stdin);

    // Send the email to the server
    if (send(sock, email, strlen(email), 0) == -1) {
        perror("Error sending email");
        return 1;
    }

    // Receive the response from the server
    if (recv(sock, response, MAX_EMAIL_SIZE, 0) == -1) {
        perror("Error receiving response");
        return 1;
    }

    // Print the response
    printf("%s", response);

    // Close the socket
    close(sock);

    return 0;
}