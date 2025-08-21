//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SERVER "smtp.example.com"
#define PORT 25

void send_email(int sockfd, const char *sender, const char *recipient, const char *subject, const char *body) {
    char buffer[1024];

    // Send HELO command
    sprintf(buffer, "HELO post-apocalyptic-client\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s\n", buffer);

    // Send MAIL FROM command
    sprintf(buffer, "MAIL FROM:<%s>\r\n", sender);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s\n", buffer);

    // Send RCPT TO command
    sprintf(buffer, "RCPT TO:<%s>\r\n", recipient);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s\n", buffer);

    // Send DATA command
    send(sockfd, "DATA\r\n", 6, 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s\n", buffer);

    // Send email contents
    sprintf(buffer, "Subject: %s\r\n\r\n%s\r\n.\r\n", subject, body);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s\n", buffer);

    // Send QUIT command
    send(sockfd, "QUIT\r\n", 7, 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s\n", buffer);
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;

    // The last remnants of civilization, an old server still crackling with life.
    printf("Searching for SMTP server...\n");

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("192.168.1.1");  // This is an example; change according to your setup.

    // Connecting to the server
    printf("Connecting to %s on port %d...\n", SERVER, PORT);
    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("connection to the server failed");
        exit(EXIT_FAILURE);
    }

    printf("Connection successful! Ready to send mails to the living...\n");

    // Email information
    const char *sender = "survivor@example.com";
    const char *recipient = "fellow.survivor@example.com";
    const char *subject = "Hope in the Wasteland";
    const char *body = "Dear friend,\n\nAs we navigate through these uncertain times, know that hope still exists. We must gather and share our experiences. Let us form a new community against the odds.\n\nStay safe,\nA fellow survivor.";

    // Send the email
    send_email(sockfd, sender, recipient, subject, body);

    // Close the socket
    close(sockfd);
    printf("Connection closed. Remain vigilant.\n");

    return 0;
}