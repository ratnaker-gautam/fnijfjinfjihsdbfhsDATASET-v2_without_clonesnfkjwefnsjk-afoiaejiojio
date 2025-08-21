//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define IMAP_PORT 143
#define BUFFER_SIZE 4096

// Function prototypes
int create_socket(const char *server_ip);
void login(int sockfd, const char *username, const char *password);
void list_mailboxes(int sockfd);
void fetch_email(int sockfd, const char *mailbox_name);
void cleanup(int sockfd, const char *message);

// Function to create a socket and connect to the IMAP server
int create_socket(const char *server_ip) {
    int sockfd;
    struct sockaddr_in server_addr;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(IMAP_PORT);
    if (inet_pton(AF_INET, server_ip, &server_addr.sin_addr) <= 0) {
        perror("Invalid address/ Address not supported");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    return sockfd;
}

// Function to handle logging in
void login(int sockfd, const char *username, const char *password) {
    char buffer[BUFFER_SIZE];

    // Send login command
    snprintf(buffer, sizeof(buffer), "a001 LOGIN %s %s\r\n", username, password);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    printf("Server response: %s\n", buffer);
}

// Function to list mailboxes
void list_mailboxes(int sockfd) {
    char buffer[BUFFER_SIZE];

    // Send list command
    snprintf(buffer, sizeof(buffer), "a002 LIST \"\" \"*\" \r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    printf("Mailboxes:\n%s\n", buffer);
}

// Function to fetch emails from a specific mailbox
void fetch_email(int sockfd, const char *mailbox_name) {
    char buffer[BUFFER_SIZE];

    // Select mailbox
    snprintf(buffer, sizeof(buffer), "a003 SELECT \"%s\"\r\n", mailbox_name);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    printf("Selected mailbox: %s\n", buffer);

    // Fetch messages
    snprintf(buffer, sizeof(buffer), "a004 FETCH 1:* (ENVELOPE)\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    printf("Fetched emails:\n%s\n", buffer);
}

// Function to clean up resources and close the connection
void cleanup(int sockfd, const char *message) {
    if (sockfd != -1) {
        close(sockfd);
    }
    if (message) {
        printf("%s\n", message);
    }
    exit(EXIT_FAILURE);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <server_ip> <username> <password>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *server_ip = argv[1];
    const char *username = argv[2];
    const char *password = argv[3];

    int sockfd = create_socket(server_ip);
    
    login(sockfd, username, password);
    list_mailboxes(sockfd);
    fetch_email(sockfd, "INBOX");
    
    cleanup(sockfd, "Disconnecting from server.");
}