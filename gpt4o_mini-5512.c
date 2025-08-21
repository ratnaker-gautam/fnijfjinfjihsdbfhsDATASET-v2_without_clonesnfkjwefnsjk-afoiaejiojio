//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <time.h>

#define IMAP_PORT 143
#define BUFFER_SIZE 1024
#define MAX_EMAILS 100
#define HOSTNAME "imap.example.com" // replace with your IMAP server

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void send_command(int sockfd, const char *command, char *response) {
    send(sockfd, command, strlen(command), 0);
    recv(sockfd, response, BUFFER_SIZE, 0);
}

void authenticate(int sockfd, const char *username, const char *password) {
    char command[BUFFER_SIZE];
    char response[BUFFER_SIZE];

    snprintf(command, sizeof(command), "A001 LOGIN %s %s\r\n", username, password);
    send_command(sockfd, command, response);
    
    printf("Server Response: %s\n", response);
}

void list_mailboxes(int sockfd) {
    char command[] = "A002 LIST \"\" \"*\"\r\n";
    char response[BUFFER_SIZE];

    send_command(sockfd, command, response);
    printf("Mailboxes:\n%s\n", response);
}

void fetch_email(int sockfd, const char *mailbox, int email_num) {
    char command[BUFFER_SIZE];
    char response[BUFFER_SIZE];

    snprintf(command, sizeof(command), "A003 FETCH %d BODY[]\r\n", email_num);
    send_command(sockfd, command, response);
    printf("Email %d:\n%s\n", email_num, response);
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char response[BUFFER_SIZE];
    const char *username = "your_email@example.com"; // replace with your email
    const char *password = "your_password"; // replace with your password

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) error("Socket creation failed");

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(IMAP_PORT);
    inet_pton(AF_INET, HOSTNAME, &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
        error("Connection failed");

    recv(sockfd, response, BUFFER_SIZE, 0);
    printf("Server Response: %s\n", response);

    authenticate(sockfd, username, password);
    list_mailboxes(sockfd);

    fetch_email(sockfd, "INBOX", 1); // fetching the first email from the INBOX

    snprintf(response, sizeof(response), "A004 LOGOUT\r\n");
    send_command(sockfd, response, response);
    printf("Server Response: %s\n", response);

    close(sockfd);
    return 0;
}