//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define POP3_PORT 110
#define BUFFER_SIZE 1024

void handleError(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

int main() {
    int sock;
    struct sockaddr_in serverAddr;
    char buffer[BUFFER_SIZE];
    char *hostname = "pop.mail.server";  // Replace with your POP3 server
    char *username = "username";          // Replace with your username
    char *password = "password";          // Replace with your password

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) handleError("Unable to create socket");

    // Setup the server address structure
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(POP3_PORT);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Replace with your server's IP

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) < 0)
        handleError("Connection failed");

    // Read server response
    recv(sock, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);

    // Send USER command
    sprintf(buffer, "USER %s\r\n", username);
    send(sock, buffer, strlen(buffer), 0);
    recv(sock, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);

    // Send PASS command
    sprintf(buffer, "PASS %s\r\n", password);
    send(sock, buffer, strlen(buffer), 0);
    recv(sock, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);

    // Send LIST command to get list of messages
    send(sock, "LIST\r\n", 7, 0);
    recv(sock, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);

    while (strstr(buffer, ".") == NULL) {
        if (recv(sock, buffer, sizeof(buffer), 0) <= 0)
            break;
        printf("Server: %s", buffer);
    }

    // Send QUIT command to exit
    send(sock, "QUIT\r\n", 7, 0);
    recv(sock, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);

    // Close the socket
    close(sock);
    return 0;
}