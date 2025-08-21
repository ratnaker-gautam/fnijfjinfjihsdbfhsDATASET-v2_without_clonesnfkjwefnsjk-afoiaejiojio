//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SMTP_SERVER "smtp.example.com"
#define SMTP_PORT 587
#define BUFFER_SIZE 1024

void send_command(int sockfd, const char *command, char *buffer) {
    send(sockfd, command, strlen(command), 0);
    recv(sockfd, buffer, BUFFER_SIZE - 1, 0);
}

void send_email(const char *from, const char *to, const char *subject, const char *body) {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    char command[BUFFER_SIZE];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    inet_pton(AF_INET, "192.168.1.1", &server_addr.sin_addr); // Replace with actual SMTP server IP

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to server failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    // Receive server greeting
    recv(sockfd, buffer, BUFFER_SIZE - 1, 0);
    printf("%s", buffer);

    // Send HELO command
    sprintf(command, "HELO localhost\r\n");
    send_command(sockfd, command, buffer);
    
    // Send MAIL FROM command
    sprintf(command, "MAIL FROM: <%s>\r\n", from);
    send_command(sockfd, command, buffer);

    // Send RCPT TO command
    sprintf(command, "RCPT TO: <%s>\r\n", to);
    send_command(sockfd, command, buffer);

    // Send DATA command
    send_command(sockfd, "DATA\r\n", buffer);
    
    // Send email headers and body
    sprintf(command, "Subject: %s\r\nFrom: %s\r\nTo: %s\r\n\r\n%s\r\n.\r\n", subject, from, to, body);
    send_command(sockfd, command, buffer);

    // Quit the session
    send_command(sockfd, "QUIT\r\n", buffer);

    // Close the socket
    close(sockfd);
}

int main() {
    char from[BUFFER_SIZE];
    char to[BUFFER_SIZE];
    char subject[BUFFER_SIZE];
    char body[BUFFER_SIZE * 2];

    // Input email details from user
    printf("Enter your email address: ");
    fgets(from, sizeof(from), stdin);
    from[strcspn(from, "\n")] = 0; // Remove newline character

    printf("Enter recipient email address: ");
    fgets(to, sizeof(to), stdin);
    to[strcspn(to, "\n")] = 0; // Remove newline character

    printf("Enter email subject: ");
    fgets(subject, sizeof(subject), stdin);
    subject[strcspn(subject, "\n")] = 0; // Remove newline character

    printf("Enter email body:\n");
    fgets(body, sizeof(body), stdin);
    body[strcspn(body, "\n")] = 0; // Remove newline character

    // Send email
    send_email(from, to, subject, body);
    printf("Email sent successfully.\n");

    return 0;
}