//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SMTP_PORT 25
#define BUFFER_SIZE 1024

void error_handling(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

void send_command(int sockfd, const char *command) {
    send(sockfd, command, strlen(command), 0);
    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("Server: %s", buffer);
}

void send_email(int sockfd, const char *from, const char *to, const char *subject, const char *body) {
    char command[BUFFER_SIZE];
    
    // Prepare and send HELO command
    snprintf(command, sizeof(command), "HELO localhost\r\n");
    send_command(sockfd, command);
    
    // Prepare and send MAIL FROM command
    snprintf(command, sizeof(command), "MAIL FROM:<%s>\r\n", from);
    send_command(sockfd, command);
    
    // Prepare and send RCPT TO command
    snprintf(command, sizeof(command), "RCPT TO:<%s>\r\n", to);
    send_command(sockfd, command);
    
    // Prepare and send DATA command
    snprintf(command, sizeof(command), "DATA\r\n");
    send_command(sockfd, command);
    
    // Send email headers and body
    snprintf(command, sizeof(command), "Subject: %s\r\n\r\n%s\r\n.\r\n", subject, body);
    send(sockfd, command, strlen(command), 0);
    
    // Get server response for DATA command
    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("Server: %s", buffer);
}

int main() {
    // User inputs for email components
    char from[100], to[100], subject[100], body[1000];
    
    printf("Enter your email address: ");
    fgets(from, sizeof(from), stdin);
    from[strcspn(from, "\n")] = 0; // Remove newline character

    printf("Enter recipient's email address: ");
    fgets(to, sizeof(to), stdin);
    to[strcspn(to, "\n")] = 0; // Remove newline character

    printf("Enter subject: ");
    fgets(subject, sizeof(subject), stdin);
    subject[strcspn(subject, "\n")] = 0; // Remove newline character

    printf("Enter email body (end with a single dot on a new line): \n");
    char *body_ptr = body;
    while (1) {
        fgets(body_ptr, BUFFER_SIZE - (body_ptr - body), stdin);
        if (strcmp(body_ptr, ".\n") == 0) break;
        body_ptr += strlen(body_ptr);
    }
    
    // Create socket
    int sockfd;
    struct sockaddr_in server_addr;

    sockfd = socket(PF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) error_handling("socket() error");

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(SMTP_PORT);

    // Connect to the SMTP server
    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1)
        error_handling("connect() error");

    // Communicate with the SMTP server and send email
    send_email(sockfd, from, to, subject, body);

    // Close the socket
    close(sockfd);
    printf("Email sent successfully!\n");

    return 0;
}