//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdbool.h>

#define SERVER "imap.example.com"
#define PORT 993
#define BUFFER_SIZE 1024

// Function prototypes
bool connect_to_server(int *sockfd);
bool authenticate(int sockfd, const char *username, const char *password);
void fetch_emails(int sockfd);
void disconnect(int sockfd);
void send_command(int sockfd, const char *cmd);
void receive_response(int sockfd, char *buffer, size_t size);

// Main function
int main() {
    int sockfd;

    // Step 1: Connect to the server
    if (!connect_to_server(&sockfd)) {
        fprintf(stderr, "Failed to connect to the server.\n");
        return EXIT_FAILURE;
    }

    // Step 2: Authenticate the user
    const char *username = "your_username@example.com";
    const char *password = "your_password";
    
    if (!authenticate(sockfd, username, password)) {
        fprintf(stderr, "Authentication failed.\n");
        disconnect(sockfd);
        return EXIT_FAILURE;
    }

    // Step 3: Fetch emails
    fetch_emails(sockfd);

    // Step 4: Disconnect
    disconnect(sockfd);
    return EXIT_SUCCESS;
}

// Connect to the IMAP server
bool connect_to_server(int *sockfd) {
    struct sockaddr_in server_addr;

    // Create socket
    *sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (*sockfd < 0) {
        perror("Socket creation failed");
        return false;
    }

    // Set up server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER, &server_addr.sin_addr);

    // Connect to server
    if (connect(*sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        return false;
    }
    printf("Connected to the server!\n");
    return true;
}

// Authenticate user
bool authenticate(int sockfd, const char *username, const char *password) {
    char command[BUFFER_SIZE];

    // Send LOGIN command
    snprintf(command, sizeof(command), "LOGIN %s %s\r\n", username, password);
    send_command(sockfd, command);
    
    // Receive response
    char response[BUFFER_SIZE];
    receive_response(sockfd, response, sizeof(response));
    
    printf("Authentication response: %s\n", response);
    
    return strstr(response, "OK") != NULL; // Check for success
}

// Fetch emails from the IMAP server
void fetch_emails(int sockfd) {
    char command[BUFFER_SIZE];

    // Select INBOX
    send_command(sockfd, "SELECT INBOX\r\n");
    char response[BUFFER_SIZE];
    receive_response(sockfd, response, sizeof(response));
    printf("Select INBOX response: %s\n", response);

    // Fetch messages
    send_command(sockfd, "FETCH 1:* (FLAGS BODY[HEADER])\r\n");
    receive_response(sockfd, response, sizeof(response));
    printf("Fetch emails response: %s\n", response);
}

// Disconnect from the server
void disconnect(int sockfd) {
    send_command(sockfd, "LOGOUT\r\n");
    printf("Logged out successfully!\n");
    close(sockfd);
}

// Send a command to the server
void send_command(int sockfd, const char *cmd) {
    send(sockfd, cmd, strlen(cmd), 0);
}

// Receive a response from the server
void receive_response(int sockfd, char *buffer, size_t size) {
    memset(buffer, 0, size);
    recv(sockfd, buffer, size - 1, 0);
}