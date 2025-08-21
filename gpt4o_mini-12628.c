//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 110
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void send_command(int sockfd, const char *command, char *response) {
    // Send command
    if (send(sockfd, command, strlen(command), 0) < 0) {
        error("Failed to send command");
    }
    // Wait for response
    recv(sockfd, response, BUFFER_SIZE - 1, 0);
    response[BUFFER_SIZE - 1] = '\0'; // Null terminate the response
    printf("Response: %s", response); // Print server response
}

void connect_to_server(const char *server_address) {
    struct sockaddr_in server;
    int sockfd;
    char buffer[BUFFER_SIZE];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("Socket creation failed");
    }

    // Define server properties
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    inet_pton(AF_INET, server_address, &server.sin_addr);

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        error("Connection failed");
    }

    // Read the server welcome message
    recv(sockfd, buffer, BUFFER_SIZE - 1, 0);
    buffer[BUFFER_SIZE - 1] = '\0';
    printf("Server: %s", buffer);

    // Authenticate user
    const char *username = "USERNAME"; // Replace with your username
    const char *password = "PASSWORD"; // Replace with your password
    char command[BUFFER_SIZE];

    snprintf(command, sizeof(command), "USER %s\r\n", username);
    send_command(sockfd, command, buffer);

    snprintf(command, sizeof(command), "PASS %s\r\n", password);
    send_command(sockfd, command, buffer);

    // List messages
    send_command(sockfd, "LIST\r\n", buffer);

    // End the session
    send_command(sockfd, "QUIT\r\n", buffer);
    close(sockfd);
}

int main() {
    const char *pop3_server = "POP3_SERVER"; // Replace with your POP3 server

    connect_to_server(pop3_server);
    return 0;
}