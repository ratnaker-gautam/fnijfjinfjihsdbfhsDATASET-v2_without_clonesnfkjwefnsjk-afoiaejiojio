//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SMTP_SERVER "smtp.example.com"
#define SMTP_PORT 587
#define BUFFER_SIZE 1024

// Function to send a command and wait for a response
int send_command(int sockfd, const char *command, char *response, size_t response_size) {
    send(sockfd, command, strlen(command), 0);
    send(sockfd, "\r\n", 2, 0); // Sending carriage return and line feed

    // Reading the response
    recv(sockfd, response, response_size - 1, 0);
    response[response_size - 1] = '\0'; // Null terminate the response

    return response[0] == '2' ? 1 : 0; // Check if the response starts with '2'
}

// Function to create SMTP client and send an email
void send_email(const char *to_email, const char *from_email, const char *subject, const char *body) {
    int sockfd;
    struct sockaddr_in smtp_server;
    char buffer[BUFFER_SIZE];

    // Creating socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation error");
        exit(EXIT_FAILURE);
    }

    // Setting up the SMTP server address
    smtp_server.sin_family = AF_INET;
    smtp_server.sin_port = htons(SMTP_PORT);
    smtp_server.sin_addr.s_addr = inet_addr("YOUR_SMTP_SERVER_IP"); // Replace with actual IP

    // Connecting to the SMTP server
    if (connect(sockfd, (struct sockaddr *)&smtp_server, sizeof(smtp_server)) < 0) {
        perror("Connection to the SMTP server failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    // Reading server response
    recv(sockfd, buffer, BUFFER_SIZE, 0);
    printf("Server: %s", buffer);

    // EHLO command
    if (!send_command(sockfd, "EHLO localhost", buffer, sizeof(buffer))) {
        printf("EHLO command failed!\n");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    printf("Server: %s", buffer);

    // AUTH LOGIN
    if (!send_command(sockfd, "AUTH LOGIN", buffer, sizeof(buffer))) {
        printf("AUTH LOGIN command failed!\n");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    printf("Server: %s", buffer);

    // Send encoded username (base64 encoded)
    const char *username = "YOUR_USERNAME"; // Provide your SMTP username
    // The username should be base64 encoded.
    // For simplicity here, we use the plain text, but in practice should be encoded
    if (!send_command(sockfd, username, buffer, sizeof(buffer))) {
        printf("Username command failed!\n");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    printf("Server: %s", buffer);

    // Send encoded password (base64 encoded)
    const char *password = "YOUR_PASSWORD"; // Provide your SMTP password
    // The password should be base64 encoded.
    // For simplicity here, we use the plain text
    if (!send_command(sockfd, password, buffer, sizeof(buffer))) {
        printf("Password command failed!\n");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    printf("Server: %s", buffer);

    // MAIL FROM command
    char mail_from_command[BUFFER_SIZE];
    snprintf(mail_from_command, sizeof(mail_from_command), "MAIL FROM:<%s>", from_email);
    if (!send_command(sockfd, mail_from_command, buffer, sizeof(buffer))) {
        printf("MAIL FROM command failed!\n");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    printf("Server: %s", buffer);

    // RCPT TO command
    char rcpt_to_command[BUFFER_SIZE];
    snprintf(rcpt_to_command, sizeof(rcpt_to_command), "RCPT TO:<%s>", to_email);
    if (!send_command(sockfd, rcpt_to_command, buffer, sizeof(buffer))) {
        printf("RCPT TO command failed!\n");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    printf("Server: %s", buffer);

    // DATA command
    if (!send_command(sockfd, "DATA", buffer, sizeof(buffer))) {
        printf("DATA command failed!\n");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    printf("Server: %s", buffer);

    // Email Data
    char email_data[BUFFER_SIZE];
    snprintf(email_data, sizeof(email_data), "Subject: %s\r\n\r\n%s\r\n.\r\n", subject, body);
    if (!send_command(sockfd, email_data, buffer, sizeof(buffer))) {
        printf("DATA command failed during email transmission!\n");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    printf("Server: %s", buffer);

    // QUIT command
    if (!send_command(sockfd, "QUIT", buffer, sizeof(buffer))) {
        printf("QUIT command failed!\n");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    printf("Server: %s", buffer);

    // Closing the socket
    close(sockfd);
    printf("Email sent successfully!\n");
}

int main() {
    const char *to = "recipient@example.com";
    const char *from = "sender@example.com";
    const char *subject = "Test Email from SMTP Client";
    const char *body = "Hello!\nThis is a test email sent using a simple SMTP client in C.";

    send_email(to, from, subject, body);

    return 0;
}