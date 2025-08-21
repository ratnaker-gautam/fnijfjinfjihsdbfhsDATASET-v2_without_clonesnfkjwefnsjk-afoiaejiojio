//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SMTP_PORT 587
#define BUFFER_SIZE 1024

// Configuration for SMTP settings
typedef struct {
    char server[100];
    char username[100];
    char password[100];
    char from[100];
    char to[100];
    char subject[100];
    char message[1024];
} SMTPConfig;

// Function to send a command and receive response from server
int send_command(int sockfd, const char *cmd, char *response) {
    send(sockfd, cmd, strlen(cmd), 0);
    recv(sockfd, response, BUFFER_SIZE, 0);
    return 0;
}

// Function to connect to the SMTP server
int connect_to_smtp(const char *server) {
    int sockfd;
    struct sockaddr_in server_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    inet_pton(AF_INET, server, &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to SMTP server failed");
        exit(EXIT_FAILURE);
    }

    return sockfd;
}

// Function to send an email
void send_email(SMTPConfig *config) {
    char response[BUFFER_SIZE];
    int sockfd = connect_to_smtp(config->server);

    // Receiving the server's greeting message
    recv(sockfd, response, BUFFER_SIZE, 0);
    printf("Server: %s", response);

    // Sending EHLO command
    char cmd[200];
    snprintf(cmd, sizeof(cmd), "EHLO %s\r\n", config->server);
    send_command(sockfd, cmd, response);
    printf("Server: %s", response);

    // Sending AUTH login
    send_command(sockfd, "AUTH LOGIN\r\n", response);
    printf("Server: %s", response);

    // Sending username
    snprintf(cmd, sizeof(cmd), "%s\r\n", config->username);
    send_command(sockfd, cmd, response);
    printf("Server: %s", response);

    // Sending password
    snprintf(cmd, sizeof(cmd), "%s\r\n", config->password);
    send_command(sockfd, cmd, response);
    printf("Server: %s", response);

    // Sending MAIL FROM
    snprintf(cmd, sizeof(cmd), "MAIL FROM: <%s>\r\n", config->from);
    send_command(sockfd, cmd, response);
    printf("Server: %s", response);

    // Sending RCPT TO
    snprintf(cmd, sizeof(cmd), "RCPT TO: <%s>\r\n", config->to);
    send_command(sockfd, cmd, response);
    printf("Server: %s", response);

    // Sending DATA
    send_command(sockfd, "DATA\r\n", response);
    printf("Server: %s", response);

    // Sending email headers and body
    snprintf(cmd, sizeof(cmd), "Subject: %s\r\nFrom: %s\r\nTo: %s\r\n\r\n%s\r\n.\r\n", config->subject, config->from, config->to, config->message);
    send_command(sockfd, cmd, response);
    printf("Server: %s", response);

    // Sending QUIT
    send_command(sockfd, "QUIT\r\n", response);
    printf("Server: %s", response);

    close(sockfd);
}

int main() {
    SMTPConfig config;

    // Configure SMTP settings
    strcpy(config.server, "smtp.example.com");
    strcpy(config.username, "your_username");
    strcpy(config.password, "your_password");
    strcpy(config.from, "from_address@example.com");
    strcpy(config.to, "to_address@example.com");
    strcpy(config.subject, "Test Email");
    strcpy(config.message, "This is a test email sent from a simple SMTP client!");

    send_email(&config);
    
    return 0;
}