//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <fcntl.h>
#include <errno.h>

#define SERVER "imap.example.com"
#define PORT 993
#define BUFFER_SIZE 1024

void handle_error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void connect_to_server(int *sockfd) {
    struct sockaddr_in server_addr;

    *sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (*sockfd < 0) {
        handle_error("Socket creation failed");
    }
    
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    
    if (inet_pton(AF_INET, SERVER, &server_addr.sin_addr) <= 0) {
        handle_error("Invalid address or address not supported");
    }
    
    if (connect(*sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        handle_error("Connection to server failed");
    }
    
    printf("Connected to IMAP server at %s:%d\n", SERVER, PORT);
}

void send_command(int sockfd, const char *cmd, char *response) {
    write(sockfd, cmd, strlen(cmd));
    write(sockfd, "\r\n", 2);
    
    printf("Sent: %s\n", cmd);
    
    memset(response, 0, BUFFER_SIZE);
    read(sockfd, response, BUFFER_SIZE - 1);
    
    printf("Received: %s\n", response);
}

void login(int sockfd, const char *username, const char *password) {
    char response[BUFFER_SIZE];
    char command[BUFFER_SIZE];

    snprintf(command, sizeof(command), "A1 LOGIN %s %s", username, password);
    send_command(sockfd, command, response);

    if (strstr(response, "A1 OK") == NULL) {
        fprintf(stderr, "Login failed!\n");
        exit(EXIT_FAILURE);
    }
    printf("Login successful!\n");
}

void list_mailboxes(int sockfd) {
    char response[BUFFER_SIZE];
    
    send_command(sockfd, "A2 LIST \"\" \"*\"", response);
    
    if (strstr(response, "A2 OK") == NULL) {
        fprintf(stderr, "Failed to list mailboxes!\n");
        exit(EXIT_FAILURE);
    }
    printf("Mailbox list received.\n");
}

void fetch_email(int sockfd, const char *mailbox, int email_number) {
    char response[BUFFER_SIZE];
    char command[BUFFER_SIZE];
    
    snprintf(command, sizeof(command), "A3 SELECT \"%s\"", mailbox);
    send_command(sockfd, command, response);
    
    snprintf(command, sizeof(command), "A4 FETCH %d BODY[]", email_number);
    send_command(sockfd, command, response);

    if (strstr(response, "A4 OK") == NULL) {
        fprintf(stderr, "Failed to fetch email!\n");
        exit(EXIT_FAILURE);
    }
    printf("Email fetched successfully.\n");
}

void close_connection(int sockfd) {
    char response[BUFFER_SIZE];
    send_command(sockfd, "A5 LOGOUT", response);
    close(sockfd);
    printf("Connection closed.\n");
}

int main() {
    int sockfd;
    
    const char *username = "your_username";
    const char *password = "your_password";
    const char *mailbox = "INBOX";
    int email_number = 1;

    printf("=== Simple IMAP Client ===\n");

    connect_to_server(&sockfd);
    login(sockfd, username, password);
    list_mailboxes(sockfd);
    fetch_email(sockfd, mailbox, email_number);
    close_connection(sockfd);

    return 0;
}