//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SMTP_SERVER "smtp.example.com"
#define SMTP_PORT 587
#define BUFFER_SIZE 1024

void send_command(int sockfd, const char *cmd);
void read_response(int sockfd, char *buffer);
void send_email(int sockfd, const char *from, const char *to, const char *subject, const char *body);

int main() {
    int sockfd;
    struct sockaddr_in server_addr;

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Error creating socket");
        return -1;
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    server_addr.sin_addr.s_addr = inet_addr("192.168.1.1"); // replace with actual SMTP server IP

    // Connect to the SMTP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to SMTP server failed");
        close(sockfd);
        return -1;
    }

    char buffer[BUFFER_SIZE];
    read_response(sockfd, buffer);

    // Hail to the SMTP server
    send_command(sockfd, "EHLO localhost");
    read_response(sockfd, buffer);

    // Begin email transactions
    const char *from = "sender@example.com";
    const char *to = "recipient@example.com";
    const char *subject = "Artistic Email";
    const char *body = "This email is sent using a simple SMTP client in C.\nBest regards,\nSMTP Artist";

    // Send the email
    send_email(sockfd, from, to, subject, body);

    // Close the socket
    close(sockfd);
    return 0;
}

void send_command(int sockfd, const char *cmd) {
    char buffer[BUFFER_SIZE];
    snprintf(buffer, sizeof(buffer), "%s\r\n", cmd);
    send(sockfd, buffer, strlen(buffer), 0);
}

void read_response(int sockfd, char *buffer) {
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("SMTP Server: %s", buffer);
}

void send_email(int sockfd, const char *from, const char *to, const char *subject, const char *body) {
    char buffer[BUFFER_SIZE];

    // Set sender
    send_command(sockfd, "MAIL FROM:");
    send_command(sockfd, from);
    read_response(sockfd, buffer);

    // Set recipient
    send_command(sockfd, "RCPT TO:");
    send_command(sockfd, to);
    read_response(sockfd, buffer);

    // Start DATA section
    send_command(sockfd, "DATA");
    read_response(sockfd, buffer);

    // Compose the email
    snprintf(buffer, sizeof(buffer),
        "From: %s\r\nTo: %s\r\nSubject: %s\r\n\r\n%s\r\n.\r\n",
        from, to, subject, body);
    send(sockfd, buffer, strlen(buffer), 0);
    read_response(sockfd, buffer);

    // Quit the session
    send_command(sockfd, "QUIT");
    read_response(sockfd, buffer);
}