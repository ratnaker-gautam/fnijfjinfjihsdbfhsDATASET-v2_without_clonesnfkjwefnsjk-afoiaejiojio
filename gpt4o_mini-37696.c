//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define MAX_LINE 1024
#define MAX_EMAILS 100
#define SMTP_PORT 587

typedef struct {
    char sender[MAX_LINE];
    char recipient[MAX_LINE];
    char subject[MAX_LINE];
    char body[MAX_LINE * 5];  // Allow for a longer body
} Email;

void construct_email(Email *email, const char *sender, const char *recipient, const char *subject, const char *body) {
    strncpy(email->sender, sender, MAX_LINE);
    strncpy(email->recipient, recipient, MAX_LINE);
    strncpy(email->subject, subject, MAX_LINE);
    strncpy(email->body, body, MAX_LINE * 5);
}

int smtp_send(const char *hostname, const Email *email) {
    struct sockaddr_in server_addr;
    int sockfd;
    char buffer[MAX_LINE];
    
    struct hostent *host = gethostbyname(hostname);
    if (host == NULL) {
        perror("gethostbyname failed");
        return -1;
    }
    
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        return -1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    memcpy(&server_addr.sin_addr.s_addr, host->h_addr_list[0], host->h_length);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to server failed");
        close(sockfd);
        return -1;
    }

    // Communicating with the SMTP server
    // Read the server response
    read(sockfd, buffer, sizeof(buffer) - 1);
    printf("Server: %s", buffer);

    // HELO command
    sprintf(buffer, "HELO localhost\r\n");
    write(sockfd, buffer, strlen(buffer));
    read(sockfd, buffer, sizeof(buffer) - 1);
    printf("Server: %s", buffer);

    // MAIL FROM command
    sprintf(buffer, "MAIL FROM: <%s>\r\n", email->sender);
    write(sockfd, buffer, strlen(buffer));
    read(sockfd, buffer, sizeof(buffer) - 1);
    printf("Server: %s", buffer);
    
    // RCPT TO command
    sprintf(buffer, "RCPT TO: <%s>\r\n", email->recipient);
    write(sockfd, buffer, strlen(buffer));
    read(sockfd, buffer, sizeof(buffer) - 1);
    printf("Server: %s", buffer);

    // DATA command
    sprintf(buffer, "DATA\r\n");
    write(sockfd, buffer, strlen(buffer));
    read(sockfd, buffer, sizeof(buffer) - 1);
    printf("Server: %s", buffer);

    // Email headers and body
    sprintf(buffer, "Subject: %s\r\n", email->subject);
    write(sockfd, buffer, strlen(buffer));
    sprintf(buffer, "\r\n%s\r\n.\r\n", email->body);
    write(sockfd, buffer, strlen(buffer));
    read(sockfd, buffer, sizeof(buffer) - 1);
    printf("Server: %s", buffer);

    // QUIT command
    sprintf(buffer, "QUIT\r\n");
    write(sockfd, buffer, strlen(buffer));
    read(sockfd, buffer, sizeof(buffer) - 1);
    printf("Server: %s", buffer);

    close(sockfd);
    return 0;
}

int main() {
    Email my_email;

    const char *smtp_server = "smtp.example.com";  // Replace with your SMTP server
    const char *sender = "sender@example.com";      // Replace with the sender email
    const char *recipient = "recipient@example.com"; // Replace with the recipient email
    const char *subject = "Test Email from C Client";
    const char *body = "Hello,\nThis is a test email sent from a C program!\nBest regards,\nC Email Client";

    construct_email(&my_email, sender, recipient, subject, body);

    int result = smtp_send(smtp_server, &my_email);
    if (result == 0) {
        printf("Email sent successfully!\n");
    } else {
        printf("Failed to send email.\n");
    }

    return 0;
}