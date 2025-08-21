//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024
#define SMTP_SERVER "smtp.example.com"  // Replace with your SMTP server
#define PORT 587                           // Commonly used port for SMTP
#define USERNAME "your_email@example.com" // Your email address
#define PASSWORD "your_password"           // Your email password

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void send_command(int sockfd, const char *command, char *response) {
    write(sockfd, command, strlen(command));
    write(sockfd, "\r\n", 2);
    read(sockfd, response, BUFFER_SIZE);
}

void send_email(const char *to, const char *subject, const char *body) {
    char buffer[BUFFER_SIZE];
    int sockfd;
    struct sockaddr_in server_addr;

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        error("Socket creation failed");
    }

    // Prepare server address struct
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SMTP_SERVER, &server_addr.sin_addr);

    // Connect to the SMTP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection to SMTP server failed");
    }

    // Read server's response
    read(sockfd, buffer, BUFFER_SIZE);
    printf("Server: %s", buffer);

    // Send HELO command
    send_command(sockfd, "EHLO localhost", buffer);
    printf("Server: %s", buffer);

    // Send AUTH LOGIN command
    send_command(sockfd, "AUTH LOGIN", buffer);
    printf("Server: %s", buffer);

    // Send username
    send_command(sockfd, (char *)USERNAME, buffer);
    printf("Server: %s", buffer);

    // Send password
    send_command(sockfd, (char *)PASSWORD, buffer);
    printf("Server: %s", buffer);

    // Send MAIL FROM command
    char mail_from[100];
    sprintf(mail_from, "MAIL FROM:<%s>", USERNAME);
    send_command(sockfd, mail_from, buffer);
    printf("Server: %s", buffer);

    // Send RCPT TO command
    char rcpt_to[100];
    sprintf(rcpt_to, "RCPT TO:<%s>", to);
    send_command(sockfd, rcpt_to, buffer);
    printf("Server: %s", buffer);

    // Send DATA command
    send_command(sockfd, "DATA", buffer);
    printf("Server: %s", buffer);

    // Send email headers and body
    snprintf(buffer, BUFFER_SIZE, "Subject: %s\r\nTo: %s\r\n\r\n%s\r\n.\r\n", subject, to, body);
    write(sockfd, buffer, strlen(buffer));
    read(sockfd, buffer, BUFFER_SIZE);
    printf("Server: %s", buffer);

    // Send QUIT command
    send_command(sockfd, "QUIT", buffer);
    printf("Server: %s", buffer);

    // Close socket
    close(sockfd);
}

int main() {
    char to[100], subject[100], body[BUFFER_SIZE];

    printf("Enter recipient email: ");
    fgets(to, sizeof(to), stdin);
    to[strcspn(to, "\n")] = 0; // Remove newline

    printf("Enter subject: ");
    fgets(subject, sizeof(subject), stdin);
    subject[strcspn(subject, "\n")] = 0; // Remove newline

    printf("Enter message body (end with a single '.'): \n");
    char line[BUFFER_SIZE];
    body[0] = '\0';
    while (1) {
        fgets(line, sizeof(line), stdin);
        if (line[0] == '.' && line[1] == '\n') {
            break;
        }
        strcat(body, line);
    }

    send_email(to, subject, body);
    printf("Email sent successfully!\n");

    return 0;
}