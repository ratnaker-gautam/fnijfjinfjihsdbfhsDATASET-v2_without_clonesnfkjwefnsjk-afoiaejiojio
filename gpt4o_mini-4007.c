//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define MAX_BUFFER 1024
#define PORT 143
#define SERVER "imap.example.com" // Replace with a valid IMAP server

// Function to recursively fetch and display mailboxes.
void fetchMailboxes(int sockfd, const char *path) {
    char buffer[MAX_BUFFER];

    snprintf(buffer, sizeof(buffer), "A001 LIST \"%s\" \"%s\"\r\n", path, "*");
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, MAX_BUFFER, 0);
    
    char *token = strtok(buffer, "\r\n");
    
    while (token != NULL) {
        if (strstr(token, "\"") != NULL) {
            char *mailbox = strchr(token, '\"') + 1;
            char *end = strrchr(mailbox, '\"');
            if (end) {
                *end = '\0';
                printf("Mailbox: %s\n", mailbox);
                // Recursive call for nested mailboxes (hypothetical)
                fetchMailboxes(sockfd, mailbox);
            }
        }
        token = strtok(NULL, "\r\n");
    }
}

// Main function to connect to the IMAP server and fetch mailboxes.
int main() {
    int sockfd;
    struct sockaddr_in server_addr;

    // Creating socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Setting server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("192.0.2.1"); // Replace with server's IP

    // Connecting to the server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("Connection to server failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    
    char response[MAX_BUFFER];
    recv(sockfd, response, sizeof(response), 0);
    printf("Server Response: %s\n", response);

    // Starting fetching mailboxes from root
    fetchMailboxes(sockfd, "");

    // Cleanup
    close(sockfd);
    return 0;
}