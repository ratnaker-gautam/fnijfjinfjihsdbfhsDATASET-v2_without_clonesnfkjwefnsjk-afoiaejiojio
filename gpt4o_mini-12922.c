//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <errno.h>

#define IMAP_PORT 993
#define BUFFER_SIZE 1024

void handle_error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int connect_to_imap_server(const char *server) {
    int sockfd;
    struct sockaddr_in server_addr;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        handle_error("Socket creation failed");
    }

    // Define server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(IMAP_PORT);
    if (inet_pton(AF_INET, server, &server_addr.sin_addr) <= 0) {
        handle_error("Invalid address / Address not supported");
    }

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        handle_error("Connection to IMAP server failed");
    }

    return sockfd;
}

void send_command(int sockfd, const char *cmd) {
    char buffer[BUFFER_SIZE];
    snprintf(buffer, sizeof(buffer), "%s\r\n", cmd);
    send(sockfd, buffer, strlen(buffer), 0);
}

void receive_response(int sockfd) {
    char buffer[BUFFER_SIZE];
    while (1) {
        memset(buffer, 0, sizeof(buffer));
        int n = recv(sockfd, buffer, sizeof(buffer) - 1, 0);
        if (n <= 0) break;
        printf("%s", buffer);
    }
}

void login_to_imap(int sockfd, const char *username, const char *password) {
    char cmd[BUFFER_SIZE];
    snprintf(cmd, sizeof(cmd), "a001 LOGIN %s %s", username, password);
    send_command(sockfd, cmd);
    receive_response(sockfd);
}

void list_mailboxes(int sockfd) {
    send_command(sockfd, "a002 LIST \"\" \"*\"");
    receive_response(sockfd);
}

void fetch_email(int sockfd, const char *mailbox, int email_number) {
    char cmd[BUFFER_SIZE];
    snprintf(cmd, sizeof(cmd), "a003 FETCH %d BODY[]", email_number);
    send_command(sockfd, cmd);
    receive_response(sockfd);
}

int main() {
    const char *imap_server = "imap.example.com"; // Replace with your IMAP server
    const char *username = "your_email@example.com"; // Your email
    const char *password = "your_password"; // Your password

    // Connect to IMAP server
    int sockfd = connect_to_imap_server(imap_server);

    // Login to IMAP
    login_to_imap(sockfd, username, password);

    // List mailboxes
    printf("\nMailboxes:\n");
    list_mailboxes(sockfd);

    // Fetch an email (sample, replace with the desired mailbox and email number)
    printf("\nFetching email number 1 from INBOX:\n");
    fetch_email(sockfd, "INBOX", 1);

    // Close the connection
    close(sockfd);
    return 0;
}