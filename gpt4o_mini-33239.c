//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SERVER_PORT 143
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void send_command(int sockfd, const char *command, char *response) {
    write(sockfd, command, strlen(command));
    write(sockfd, "\r\n", 2);
    read(sockfd, response, BUFFER_SIZE);
    response[BUFFER_SIZE - 1] = '\0'; // Ensure null-termination
}

void fetch_email_headers(int sockfd) {
    char buffer[BUFFER_SIZE];
    char *command = "a001 SELECT INBOX";
    
    send_command(sockfd, command, buffer);
    printf("Server response: %s\n", buffer);

    command = "a002 FETCH 1:* (ENVELOPE)";
    send_command(sockfd, command, buffer);
    printf("Email Headers: %s\n", buffer);
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char response[BUFFER_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("Failed to create socket");
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Change to your IMAP server IP

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Failed to connect to IMAP server");
    }

    read(sockfd, response, BUFFER_SIZE - 1);
    response[BUFFER_SIZE - 1] = '\0'; // Ensure null-termination
    printf("Server says: %s\n", response);

    // Login (Replace USER and PASS with actual credentials)
    char *login_command = "a000 LOGIN USER PASS";
    send_command(sockfd, login_command, response);
    printf("Login response: %s\n", response);

    fetch_email_headers(sockfd);
    
    // Log out
    char *logout_command = "a003 LOGOUT";
    send_command(sockfd, logout_command, response);
    printf("Logout response: %s\n", response);

    close(sockfd);
    return 0;
}