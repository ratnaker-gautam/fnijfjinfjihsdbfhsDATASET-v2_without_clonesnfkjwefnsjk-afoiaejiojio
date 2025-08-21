//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 110  // Default POP3 port
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void simple_send(int sockfd, const char *msg) {
    if (send(sockfd, msg, strlen(msg), 0) < 0) {
        error("Send failed");
    }
}

void simple_receive(int sockfd, char *buffer, size_t size) {
    memset(buffer, 0, size);
    if (recv(sockfd, buffer, size - 1, 0) < 0) {
        error("Receive failed");
    }
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    const char *hostname = "pop.example.com"; // Replace with your POP3 server
    const char *username = "your-email@example.com"; // Your email
    const char *password = "your-password"; // Your password

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("Failed to create socket");
    }

    // Configure server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("192.0.2.0"); // Replace with your POP3 server IP

    // Connect to POP3 server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection failed");
    }

    // Receive server greeting
    simple_receive(sockfd, buffer, BUFFER_SIZE);
    printf("Server: %s", buffer);

    // Send USER command
    char command[BUFFER_SIZE];
    snprintf(command, sizeof(command), "USER %s\r\n", username);
    simple_send(sockfd, command);
    simple_receive(sockfd, buffer, BUFFER_SIZE);
    printf("Server: %s", buffer);

    // Send PASS command
    snprintf(command, sizeof(command), "PASS %s\r\n", password);
    simple_send(sockfd, command);
    simple_receive(sockfd, buffer, BUFFER_SIZE);
    printf("Server: %s", buffer);

    // Send LIST command
    simple_send(sockfd, "LIST\r\n");
    simple_receive(sockfd, buffer, BUFFER_SIZE);
    printf("Server: %s", buffer);

    // Parse the list of emails
    char *line = strtok(buffer, "\r\n");
    while (line != NULL) {
        printf("Email: %s\n", line);
        line = strtok(NULL, "\r\n");
    }

    // Send QUIT command
    simple_send(sockfd, "QUIT\r\n");
    simple_receive(sockfd, buffer, BUFFER_SIZE);
    printf("Server: %s", buffer);

    // Close the socket
    close(sockfd);
    return 0;
}