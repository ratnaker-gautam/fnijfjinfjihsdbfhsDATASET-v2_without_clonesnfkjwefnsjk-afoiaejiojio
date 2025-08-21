//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

// SMTP commands
#define SMTP_SERVER "smtp.example.com"
#define SMTP_PORT 25

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void send_command(int sockfd, const char *cmd, const char *arg) {
    if (arg) {
        dprintf(sockfd, "%s %s\r\n", cmd, arg);
    } else {
        dprintf(sockfd, "%s\r\n", cmd);
    }
}

void read_response(int sockfd) {
    char buffer[256];
    int n = read(sockfd, buffer, 255);
    buffer[n] = '\0';
    printf("Server: %s", buffer);
}

void send_email(int sockfd, const char *from, const char *to, const char *subject, const char *body) {
    send_command(sockfd, "HELO", "localhost");
    read_response(sockfd);

    send_command(sockfd, "MAIL", from);
    read_response(sockfd);

    send_command(sockfd, "RCPT", to);
    read_response(sockfd);

    send_command(sockfd, "DATA", NULL);
    read_response(sockfd);

    // Prepare email data
    char email_data[512];
    snprintf(email_data, sizeof(email_data), "From: %s\r\nTo: %s\r\nSubject: %s\r\n\r\n%s\r\n.", from, to, subject, body);
    
    dprintf(sockfd, "%s", email_data);
    read_response(sockfd);

    send_command(sockfd, "QUIT", NULL);
    read_response(sockfd);
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;

    // Surprise! Creating a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("Unexpected: Could not create socket");
    }

    // Surprise! Setting up the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    server_addr.sin_addr.s_addr = inet_addr("192.0.2.1"); // Example IP

    // Surprise! Connecting to the SMTP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr))) {
        error("Unexpected: Could not connect to SMTP server");
    }

    // Reading the server's initial response
    read_response(sockfd);

    // Surprise! Sending an email
    const char *from = "you@example.com";
    const char *to = "recipient@example.com";
    const char *subject = "Surprising SMTP Email!";
    const char *body = "Hello! This is a surprising email sent using a simple SMTP client in C!";

    send_email(sockfd, from, to, subject, body);

    // Surprising end of the program
    close(sockfd);
    printf("Email sent from %s to %s successfully!\nSurprise ending the SMTP client program!\n", from, to);

    return 0;
}