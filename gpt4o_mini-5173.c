//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define IMAP_PORT 993
#define BUFFER_SIZE 1024

void handle_error(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

void send_command(int sockfd, const char *command, char *response) {
    send(sockfd, command, strlen(command), 0);
    recv(sockfd, response, BUFFER_SIZE, 0);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <server> <username> <password>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *server = argv[1];
    const char *username = argv[2];
    const char *password = argv[3];

    int sockfd;
    struct sockaddr_in server_addr;
    char response[BUFFER_SIZE];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        handle_error("Socket creation failed");
    }

    // Define server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(IMAP_PORT);
    server_addr.sin_addr.s_addr = inet_addr(server);

    // Connect to the IMAP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        handle_error("Could not connect to server");
    }

    // Read the server greeting
    recv(sockfd, response, BUFFER_SIZE, 0);
    printf("Server: %s\n", response);

    // Login with username and password
    char login_command[BUFFER_SIZE];
    snprintf(login_command, sizeof(login_command), "a1 LOGIN %s %s\r\n", username, password);
    send_command(sockfd, login_command, response);
    printf("Login Response: %s\n", response);

    // Request list of mailboxes
    const char *list_command = "a2 LIST \"\" \"*\"\r\n";
    send_command(sockfd, list_command, response);
    printf("Mailbox List Response: \n%s", response);

    // Select inbox mailbox
    const char *select_command = "a3 SELECT INBOX\r\n";
    send_command(sockfd, select_command, response);
    printf("Select Inbox Response: %s\n", response);

    // Logout from the server
    const char *logout_command = "a4 LOGOUT\r\n";
    send_command(sockfd, logout_command, response);
    printf("Logout Response: %s\n", response);

    // Close the socket connection
    close(sockfd);
    return EXIT_SUCCESS;
}