//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <errno.h>

#define IMAP_PORT 143
#define BUFFER_SIZE 1024
#define SERVER "imap.example.com" // Change to your IMAP server

void handle_error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void send_command(int sockfd, const char *command, char *response) {
    sprintf(response, "%s\r\n", command);
    if (send(sockfd, response, strlen(response), 0) < 0) {
        handle_error("send");
    }

    memset(response, 0, BUFFER_SIZE);
    if (recv(sockfd, response, BUFFER_SIZE - 1, 0) < 0) {
        handle_error("recv");
    }
}

void login(int sockfd) {
    char response[BUFFER_SIZE];
    char command[BUFFER_SIZE];

    // Send LOGIN command
    printf("Logging in...\n");
    snprintf(command, sizeof(command), "A001 LOGIN username password"); // Replace with valid username and password
    send_command(sockfd, command, response);
    printf("Server response: %s\n", response);
}

void list_mailboxes(int sockfd) {
    char response[BUFFER_SIZE];
    char command[BUFFER_SIZE];

    // Send LIST command
    printf("Listing mailboxes...\n");
    snprintf(command, sizeof(command), "A002 LIST \"\" \"*\"");
    send_command(sockfd, command, response);
    printf("Server response: %s\n", response);
}

void fetch_mail(int sockfd, const char *mailbox) {
    char response[BUFFER_SIZE];
    char command[BUFFER_SIZE];

    // Send SELECT command for a specific mailbox
    snprintf(command, sizeof(command), "A003 SELECT \"%s\"", mailbox);
    send_command(sockfd, command, response);
    printf("Server response: %s\n", response);

    // Send FETCH command to get messages
    snprintf(command, sizeof(command), "A004 FETCH 1 BODY[]"); // Fetch the first message
    send_command(sockfd, command, response);
    printf("Server response: %s\n", response);
}

int main(int argc, char *argv[]) {
    struct sockaddr_in server_addr;
    int sockfd;

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        handle_error("socket");
    }

    // Setup server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(IMAP_PORT);

    // Convert IP address
    if (inet_pton(AF_INET, SERVER, &server_addr.sin_addr) <= 0) {
        handle_error("inet_pton");
    }

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        handle_error("connect");
    }

    printf("Connected to IMAP server: %s\n", SERVER);

    // Read welcome message
    char welcome_msg[BUFFER_SIZE];
    recv(sockfd, welcome_msg, BUFFER_SIZE - 1, 0);
    printf("Server Welcome Message: %s\n", welcome_msg);

    // Perform login
    login(sockfd);

    // List mailboxes
    list_mailboxes(sockfd);

    // Fetch mail (replace "INBOX" with desired mailbox)
    fetch_mail(sockfd, "INBOX");

    // Logout from server
    send_command(sockfd, "A005 LOGOUT", welcome_msg);
    printf("Server response: %s\n", welcome_msg);

    // Close socket
    close(sockfd);
    printf("Disconnected from IMAP server.\n");
    
    return EXIT_SUCCESS;
}