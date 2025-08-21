//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define MAX_EMAIL_LENGTH 256
#define MAX_NAME_LENGTH 50
#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 500
#define SERVER_PORT 25
#define BUFFER_SIZE 1024

void clear_buffer(char *buffer, size_t size) {
    memset(buffer, 0, size);
}

void connect_to_server(int *sockfd, const char *server_ip) {
    struct sockaddr_in server_addr;

    *sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (*sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, server_ip, &server_addr.sin_addr);

    if (connect(*sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to server failed");
        close(*sockfd);
        exit(EXIT_FAILURE);
    }
}

void send_email(int sockfd, const char *sender, const char *recipient, const char *subject, const char *body) {
    char buffer[BUFFER_SIZE];

    sprintf(buffer, "HELO example.com\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);

    sprintf(buffer, "MAIL FROM: <%s>\r\n", sender);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);

    sprintf(buffer, "RCPT TO: <%s>\r\n", recipient);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);

    sprintf(buffer, "DATA\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);

    sprintf(buffer, "Subject: %s\r\n\r\n%s\r\n.\r\n", subject, body);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);

    sprintf(buffer, "QUIT\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
}

int main() {
    char sender[MAX_EMAIL_LENGTH], recipient[MAX_EMAIL_LENGTH];
    char subject[MAX_SUBJECT_LENGTH], body[MAX_BODY_LENGTH];

    printf("Enter your email address: ");
    fgets(sender, sizeof(sender), stdin);
    strtok(sender, "\n"); // Remove newline

    printf("Enter recipient email address: ");
    fgets(recipient, sizeof(recipient), stdin);
    strtok(recipient, "\n"); // Remove newline

    printf("Enter the subject: ");
    fgets(subject, sizeof(subject), stdin);
    strtok(subject, "\n"); // Remove newline

    printf("Enter the email body:\n");
    fgets(body, sizeof(body), stdin);
    strtok(body, "\n"); // Remove newline

    int sockfd;
    const char *server_ip = "127.0.0.1"; // Change to your SMTP server IP

    connect_to_server(&sockfd, server_ip);
    send_email(sockfd, sender, recipient, subject, body);

    close(sockfd);
    printf("Email sent successfully!\n");

    return 0;
}