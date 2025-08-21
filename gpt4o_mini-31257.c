//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdbool.h>

#define PORT 993
#define BUFFER_SIZE 1024

// Function to execute a command and return the response
bool execute_command(int sockfd, const char* command, char* response) {
    // Send command to the server
    if (send(sockfd, command, strlen(command), 0) < 0) {
        perror("send failed");
        return false;
    }

    // Receive the response
    memset(response, 0, BUFFER_SIZE);
    if (recv(sockfd, response, BUFFER_SIZE - 1, 0) < 0) {
        perror("recv failed");
        return false;
    }
    
    printf("Server Response: %s\n", response);
    return true;
}

// Function to authenticate a user
bool authenticate_user(int sockfd, const char* username, const char* password) {
    char command[BUFFER_SIZE];
    char response[BUFFER_SIZE];

    // Send the LOGIN command
    snprintf(command, sizeof(command), "a001 LOGIN %s %s\r\n", username, password);
    if (!execute_command(sockfd, command, response)) {
        return false;
    }

    return strstr(response, "OK") != NULL;
}

// Function to list available mailboxes
void list_mailboxes(int sockfd) {
    char command[BUFFER_SIZE];
    char response[BUFFER_SIZE];

    // Send the LIST command
    snprintf(command, sizeof(command), "a002 LIST \"\" \"*\"\r\n");
    if (execute_command(sockfd, command, response)) {
        printf("Mailboxes:\n%s\n", response);
    }
}

// Function to fetch mails from a selected mailbox
void fetch_mails(int sockfd, const char* mailbox) {
    char command[BUFFER_SIZE];
    char response[BUFFER_SIZE];

    // Select the mailbox
    snprintf(command, sizeof(command), "a003 SELECT \"%s\"\r\n", mailbox);
    if (!execute_command(sockfd, command, response)) {
        return;
    }

    // Fetch emails
    snprintf(command, sizeof(command), "a004 FETCH 1:* (ENVELOPE)\r\n");
    if (execute_command(sockfd, command, response)) {
        printf("Emails in %s:\n%s\n", mailbox, response);
    }
}

// Main function for the IMAP client
int main() {
    struct sockaddr_in server_addr;
    int sockfd;

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Localhost

    // Connect to the IMAP server
    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to server failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    printf("Connected to the IMAP server.\n");

    // Replace these with actual username and password
    const char* username = "your_username";
    const char* password = "your_password";

    // Authenticate the user
    if (authenticate_user(sockfd, username, password)) {
        printf("Authentication successful.\n");
        
        // List mailboxes
        list_mailboxes(sockfd);

        // Fetch mails from a specific mailbox
        fetch_mails(sockfd, "INBOX");
    } else {
        printf("Authentication failed.\n");
    }

    // Close the socket
    close(sockfd);
    return 0;
}