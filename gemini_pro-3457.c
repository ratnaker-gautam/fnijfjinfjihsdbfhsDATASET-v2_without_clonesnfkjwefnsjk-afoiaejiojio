//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>
#include <arpa/inet.h>

// Define email client constants
#define SMTP_PORT 25
#define MAX_LINE_LENGTH 1024

// Define email message structure
typedef struct email {
    char from[MAX_LINE_LENGTH];
    char to[MAX_LINE_LENGTH];
    char subject[MAX_LINE_LENGTH];
    char body[MAX_LINE_LENGTH];
} email;

// Send email using SMTP protocol
int send_email(email *email, char *smtp_server) {
    // Create a socket for communication
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return -1;
    }

    // Resolve SMTP server address
    struct hostent *host = gethostbyname(smtp_server);
    if (host == NULL) {
        perror("gethostbyname");
        close(sockfd);
        return -1;
    }

    // Create SMTP server address structure
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(SMTP_PORT);
    memcpy(&servaddr.sin_addr, host->h_addr, host->h_length);

    // Connect to SMTP server
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        close(sockfd);
        return -1;
    }

    // Receive server greeting
    char line[MAX_LINE_LENGTH];
    if (recv(sockfd, line, MAX_LINE_LENGTH, 0) < 0) {
        perror("recv");
        close(sockfd);
        return -1;
    }

    // Send HELO command
    snprintf(line, MAX_LINE_LENGTH, "HELO %s\r\n", "localhost");
    if (send(sockfd, line, strlen(line), 0) < 0) {
        perror("send");
        close(sockfd);
        return -1;
    }

    // Receive server response
    if (recv(sockfd, line, MAX_LINE_LENGTH, 0) < 0) {
        perror("recv");
        close(sockfd);
        return -1;
    }

    // Send MAIL FROM command
    snprintf(line, MAX_LINE_LENGTH, "MAIL FROM: <%s>\r\n", email->from);
    if (send(sockfd, line, strlen(line), 0) < 0) {
        perror("send");
        close(sockfd);
        return -1;
    }

    // Receive server response
    if (recv(sockfd, line, MAX_LINE_LENGTH, 0) < 0) {
        perror("recv");
        close(sockfd);
        return -1;
    }

    // Send RCPT TO command
    snprintf(line, MAX_LINE_LENGTH, "RCPT TO: <%s>\r\n", email->to);
    if (send(sockfd, line, strlen(line), 0) < 0) {
        perror("send");
        close(sockfd);
        return -1;
    }

    // Receive server response
    if (recv(sockfd, line, MAX_LINE_LENGTH, 0) < 0) {
        perror("recv");
        close(sockfd);
        return -1;
    }

    // Send DATA command
    snprintf(line, MAX_LINE_LENGTH, "DATA\r\n");
    if (send(sockfd, line, strlen(line), 0) < 0) {
        perror("send");
        close(sockfd);
        return -1;
    }

    // Receive server response
    if (recv(sockfd, line, MAX_LINE_LENGTH, 0) < 0) {
        perror("recv");
        close(sockfd);
        return -1;
    }

    // Send email subject
    snprintf(line, MAX_LINE_LENGTH, "Subject: %s\r\n", email->subject);
    if (send(sockfd, line, strlen(line), 0) < 0) {
        perror("send");
        close(sockfd);
        return -1;
    }

    // Send email body
    snprintf(line, MAX_LINE_LENGTH, "%s\r\n", email->body);
    if (send(sockfd, line, strlen(line), 0) < 0) {
        perror("send");
        close(sockfd);
        return -1;
    }

    // Send email end marker
    snprintf(line, MAX_LINE_LENGTH, ".\r\n");
    if (send(sockfd, line, strlen(line), 0) < 0) {
        perror("send");
        close(sockfd);
        return -1;
    }

    // Receive server response
    if (recv(sockfd, line, MAX_LINE_LENGTH, 0) < 0) {
        perror("recv");
        close(sockfd);
        return -1;
    }

    // Send QUIT command
    snprintf(line, MAX_LINE_LENGTH, "QUIT\r\n");
    if (send(sockfd, line, strlen(line), 0) < 0) {
        perror("send");
        close(sockfd);
        return -1;
    }

    // Receive server response
    if (recv(sockfd, line, MAX_LINE_LENGTH, 0) < 0) {
        perror("recv");
        close(sockfd);
        return -1;
    }

    // Close the socket
    close(sockfd);

    return 0;
}

// Main function
int main() {
    // Create an email message
    email email;
    strcpy(email.from, "sender@example.com");
    strcpy(email.to, "recipient@example.com");
    strcpy(email.subject, "Hello World!");
    strcpy(email.body, "This is a test email.");

    // Send the email
    int result = send_email(&email, "smtp.example.com");
    if (result < 0) {
        printf("Error sending email.\n");
        return -1;
    }

    printf("Email sent successfully.\n");

    return 0;
}