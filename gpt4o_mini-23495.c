//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SERVER_PORT 993
#define BUFFER_SIZE 1024

void handle_error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void read_line(int sockfd, char *buffer, size_t buffer_size) {
    memset(buffer, 0, buffer_size);
    ssize_t bytes_read = read(sockfd, buffer, buffer_size - 1);
    if (bytes_read < 0) {
        handle_error("Failed to read from socket");
    }
}

void write_line(int sockfd, const char *message) {
    ssize_t bytes_written = write(sockfd, message, strlen(message));
    if (bytes_written < 0) {
        handle_error("Failed to write to socket");
    }
}

void connect_to_server(int *sockfd, const char *hostname) {
    struct sockaddr_in server_address;
    *sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (*sockfd < 0) {
        handle_error("Cannot create socket");
    }

    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(SERVER_PORT);
    server_address.sin_addr.s_addr = inet_addr(hostname);

    if (connect(*sockfd, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        handle_error("Connection failed");
    }
}

void login(int sockfd, const char *username, const char *password) {
    char buffer[BUFFER_SIZE];
    char command[BUFFER_SIZE];

    snprintf(command, sizeof(command), "A001 LOGIN %s %s\r\n", username, password);
    write_line(sockfd, command);
    read_line(sockfd, buffer, sizeof(buffer));
    printf("Server response: %s", buffer);
}

void fetch_mailbox_summary(int sockfd) {
    char buffer[BUFFER_SIZE];
    const char *command = "A002 SELECT INBOX\r\n";
    
    write_line(sockfd, command);
    read_line(sockfd, buffer, sizeof(buffer));
    printf("Mailbox summary: %s", buffer);
    
    // Additional processing to extract useful information could be done here
}

int main() {
    int sockfd;
    const char *hostname = "127.0.0.1"; // Replace with your IMAP server address
    const char *username = "user@example.com"; // Replace with your email
    const char *password = "password"; // Replace with your password

    connect_to_server(&sockfd, hostname);
    printf("Connected to IMAP server.\n");

    login(sockfd, username, password);
    fetch_mailbox_summary(sockfd);

    close(sockfd);
    return 0;
}