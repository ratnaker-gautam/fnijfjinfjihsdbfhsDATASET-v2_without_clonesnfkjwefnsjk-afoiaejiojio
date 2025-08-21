//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define MAX_BUFFER 4096
#define SERVER_PORT 143
#define SERVER "imap.example.com" // Replace with your IMAP server

// Function prototypes
void error(const char *msg);
void send_command(int sockfd, const char *cmd);
void receive_response(int sockfd);
void list_mailboxes(int sockfd);

// Main function
int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char *username = "your_username";   // Replace with your username
    char *password = "your_password";   // Replace with your password

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        error("Error creating socket");
    }

    // Set up server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    
    // Convert IP address from text to binary form
    if (inet_pton(AF_INET, SERVER, &server_addr.sin_addr) <= 0) {
        error("Invalid address or address not supported");
    }

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection failed");
    }

    printf("Connected to IMAP server at %s:%d\n", SERVER, SERVER_PORT);

    // Receiving greeting from server
    receive_response(sockfd);

    // Login to the server
    char login_cmd[MAX_BUFFER];
    snprintf(login_cmd, sizeof(login_cmd), "A001 LOGIN %s %s\r\n", username, password);
    send_command(sockfd, login_cmd);
    receive_response(sockfd);

    // List mailboxes
    list_mailboxes(sockfd);

    // Logout and close the connection
    send_command(sockfd, "A002 LOGOUT\r\n");
    receive_response(sockfd);
    close(sockfd);
    printf("Disconnected from IMAP server.\n");

    return 0;
}

// Function to send command to server
void send_command(int sockfd, const char *cmd) {
    if (send(sockfd, cmd, strlen(cmd), 0) < 0) {
        error("Error sending command to server");
    }
}

// Function to receive response from server
void receive_response(int sockfd) {
    char buffer[MAX_BUFFER];
    memset(buffer, 0, sizeof(buffer));
    int bytes_received = recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    if (bytes_received < 0) {
        error("Error receiving response from server");
    }
    printf("Server: %s", buffer);
}

// Function to list mailboxes
void list_mailboxes(int sockfd) {
    send_command(sockfd, "A003 LIST \"\" \"*\"\r\n");
    printf("Fetching mailbox list...\n");
    receive_response(sockfd);
}

// Error handling function
void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}