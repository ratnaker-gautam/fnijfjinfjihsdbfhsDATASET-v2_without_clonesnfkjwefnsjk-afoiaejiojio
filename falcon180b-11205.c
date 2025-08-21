//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define BUFFER_SIZE 1024

void send_email(int sockfd, char* recipient, char* subject, char* body) {
    char buffer[BUFFER_SIZE];
    char* ptr = buffer;
    memset(buffer, 0, BUFFER_SIZE);

    // HELO command
    sprintf(ptr, "HELO client\r\n");
    ptr += strlen(ptr);

    // MAIL FROM command
    sprintf(ptr, "MAIL FROM: sender@example.com\r\n");
    ptr += strlen(ptr);

    // RCPT TO command
    sprintf(ptr, "RCPT TO: %s\r\n", recipient);
    ptr += strlen(ptr);

    // DATA command
    sprintf(ptr, "DATA\r\n");
    ptr += strlen(ptr);

    // Email headers
    sprintf(ptr, "Subject: %s\r\n", subject);
    ptr += strlen(ptr);
    sprintf(ptr, "Content-Type: text/plain\r\n");
    ptr += strlen(ptr);
    sprintf(ptr, "Content-Transfer-Encoding: 7bit\r\n");
    ptr += strlen(ptr);
    sprintf(ptr, "\r\n");
    ptr += strlen(ptr);

    // Email body
    strcat(ptr, body);
    strcat(ptr, "\r\n.\r\n");

    // Send data
    send(sockfd, buffer, strlen(buffer), 0);
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Initialize server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(25);
    inet_pton(AF_INET, "smtp.example.com", &server_addr.sin_addr);

    // Connect to server
    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    // Send email
    char* recipient = "recipient@example.com";
    char* subject = "Test Email";
    char* body = "This is a test email sent from a C program.";
    send_email(sockfd, recipient, subject, body);

    // Close socket
    close(sockfd);

    return 0;
}