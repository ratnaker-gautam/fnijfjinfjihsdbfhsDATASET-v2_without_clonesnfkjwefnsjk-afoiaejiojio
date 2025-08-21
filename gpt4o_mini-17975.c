//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <errno.h>

#define SERVER "imap.example.com" // Replace with the IMAP server
#define PORT 993 // Default IMAP over SSL port
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

// Connect to the IMAP server
int connect_to_server(const char *server, int port) {
    int sockfd;
    struct sockaddr_in serv_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
        error("Error opening socket");

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);

    // Convert the server address
    if (inet_pton(AF_INET, server, &serv_addr.sin_addr) <= 0)
        error("Invalid address/ Address not supported");

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        error("Connection failed");

    return sockfd;
}

// Send a command to the server and receive the response
void send_command(int sockfd, const char *command, char *response) {
    char buffer[BUFFER_SIZE];
    
    snprintf(buffer, sizeof(buffer), "%s\r\n", command);
    send(sockfd, buffer, strlen(buffer), 0);

    recv(sockfd, response, BUFFER_SIZE, 0);
}

// Log in to the IMAP server
void login(int sockfd, const char *username, const char *password) {
    char response[BUFFER_SIZE];

    char command[BUFFER_SIZE];
    snprintf(command, sizeof(command), "LOGIN %s %s", username, password);
    send_command(sockfd, command, response);

    printf("Login response: %s\n", response);
}

// List the mailboxes
void list_mailboxes(int sockfd) {
    char response[BUFFER_SIZE];
    send_command(sockfd, "LIST \"\" \"*\"", response);

    printf("Mailbox List:\n%s\n", response);
}

// Fetch emails from a specified mailbox
void fetch_emails(int sockfd, const char *mailbox) {
    char response[BUFFER_SIZE];
    char command[BUFFER_SIZE];

    snprintf(command, sizeof(command), "SELECT \"%s\"", mailbox);
    send_command(sockfd, command, response);
    printf("Select response: %s\n", response);

    snprintf(command, sizeof(command), "SEARCH ALL");
    send_command(sockfd, command, response);
    printf("Search response: %s\n", response);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <username> <password> <mailbox>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *username = argv[1];
    const char *password = argv[2];
    const char *mailbox = argv[3];

    int sockfd = connect_to_server(SERVER, PORT);

    char response[BUFFER_SIZE];

    // Begin communication with the IMAP server
    recv(sockfd, response, BUFFER_SIZE, 0);
    printf("Server ready: %s\n", response);

    // Log in
    login(sockfd, username, password);

    // List mailboxes
    list_mailboxes(sockfd);

    // Fetch emails from the specified mailbox
    fetch_emails(sockfd, mailbox);

    // Close the socket
    close(sockfd);
    return 0;
}