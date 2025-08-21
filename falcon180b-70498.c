//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

// Function to send email
void send_email(int sockfd, char* to, char* subject, char* message) {
    char buffer[BUFFER_SIZE];

    // Create email header
    sprintf(buffer, "MAIL FROM:<sender@example.com>\r\n");
    send(sockfd, buffer, strlen(buffer), 0);

    sprintf(buffer, "RCPT TO:<%s>\r\n", to);
    send(sockfd, buffer, strlen(buffer), 0);

    sprintf(buffer, "Subject:%s\r\n", subject);
    send(sockfd, buffer, strlen(buffer), 0);

    sprintf(buffer, "Content-Type: text/plain\r\n");
    send(sockfd, buffer, strlen(buffer), 0);

    sprintf(buffer, "\r\n%s", message);
    send(sockfd, buffer, strlen(buffer), 0);

    sprintf(buffer, ".\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char* to = "recipient@example.com";
    char* subject = "Test Email";
    char* message = "Hello, World!";

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Socket creation failed\n");
        exit(1);
    }

    // Set server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(25);
    inet_pton(AF_INET, "smtp.example.com", &server_addr.sin_addr);

    // Connect to server
    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        printf("Connection failed\n");
        exit(1);
    }

    // Send email
    send_email(sockfd, to, subject, message);

    // Close socket
    close(sockfd);

    printf("Email sent successfully\n");

    return 0;
}