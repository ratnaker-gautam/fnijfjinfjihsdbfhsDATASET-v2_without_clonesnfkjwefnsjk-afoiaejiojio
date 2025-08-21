//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define MAX_BUFFER_SIZE 1024
#define SMTP_SERVER "post-apocalypse.mailserver.com"
#define SMTP_PORT 587

void die(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

void send_email(int sockfd, const char *from, const char *to, const char *subject, const char *body) {
    char buffer[MAX_BUFFER_SIZE];

    // Send HELO command
    snprintf(buffer, sizeof(buffer), "HELO %s\r\n", "survivor.mailer");
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);

    // Authenticate if needed
    snprintf(buffer, sizeof(buffer), "MAIL FROM:<%s>\r\n", from);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);

    snprintf(buffer, sizeof(buffer), "RCPT TO:<%s>\r\n", to);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);

    send(sockfd, "DATA\r\n", 6, 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);

    // Email content
    snprintf(buffer, sizeof(buffer), "Subject: %s\r\nFrom: %s\r\nTo: %s\r\n\r\n%s\r\n.\r\n", subject, from, to, body);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);

    // End the connection
    send(sockfd, "QUIT\r\n", 6, 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server: %s", buffer);
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;

    // Post-apocalyptic environment setup
    printf("Connecting to the remnants of SMTP server...\n");
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        die("Socket creation failed!");
    }

    // Set up the server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    server_addr.sin_addr.s_addr = inet_addr("192.168.1.1"); // Hypothetical remaining server

    // Attempt to connect to SMTP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        die("Failed to connect to the SMTP server!");
    }
    printf("Successfully connected to the SMTP server.\n");

    char from[] = "survivor@post-apocalyptic.com";
    char to[] = "fellow.survivor@wasteland.com";
    char subject[] = "Hope in the Ruins";
    char body[] = "Greetings, fellow survivor. In these troubled times, we must hold on to hope.";

    // Send email
    send_email(sockfd, from, to, subject, body);
    
    // Cleaning up and goodbye
    printf("Email sent into the void. Survival is still possible.\n");
    close(sockfd);
    return 0;
}