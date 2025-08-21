//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>

// Define the maximum size of the email message
#define MAX_EMAIL_SIZE 1024

// Define the SMTP port number
#define SMTP_PORT 25

// Define the SMTP server address
#define SMTP_SERVER "smtp.example.com"

// Define the email sender address
#define SENDER_ADDRESS "sender@example.com"

// Define the email recipient address
#define RECIPIENT_ADDRESS "recipient@example.com"

// Define the email subject
#define SUBJECT "Hello, world!"

// Define the email body
#define BODY "This is an email message sent using a C program."

// Send an email using the SMTP protocol
int send_email(char *sender, char *recipient, char *subject, char *body) {
    // Create a socket for the SMTP connection
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return -1;
    }

    // Connect to the SMTP server
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    if (inet_pton(AF_INET, SMTP_SERVER, &server_addr.sin_addr) <= 0) {
        perror("inet_pton");
        close(sockfd);
        return -1;
    }
    if (connect(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        close(sockfd);
        return -1;
    }

    // Send the HELO command
    char helo_command[1024];
    sprintf(helo_command, "HELO %s\r\n", "localhost");
    if (send(sockfd, helo_command, strlen(helo_command), 0) == -1) {
        perror("send");
        close(sockfd);
        return -1;
    }

    // Receive the HELO response
    char helo_response[1024];
    if (recv(sockfd, helo_response, sizeof(helo_response), 0) == -1) {
        perror("recv");
        close(sockfd);
        return -1;
    }

    // Send the MAIL FROM command
    char mail_from_command[1024];
    sprintf(mail_from_command, "MAIL FROM: <%s>\r\n", sender);
    if (send(sockfd, mail_from_command, strlen(mail_from_command), 0) == -1) {
        perror("send");
        close(sockfd);
        return -1;
    }

    // Receive the MAIL FROM response
    char mail_from_response[1024];
    if (recv(sockfd, mail_from_response, sizeof(mail_from_response), 0) == -1) {
        perror("recv");
        close(sockfd);
        return -1;
    }

    // Send the RCPT TO command
    char rcpt_to_command[1024];
    sprintf(rcpt_to_command, "RCPT TO: <%s>\r\n", recipient);
    if (send(sockfd, rcpt_to_command, strlen(rcpt_to_command), 0) == -1) {
        perror("send");
        close(sockfd);
        return -1;
    }

    // Receive the RCPT TO response
    char rcpt_to_response[1024];
    if (recv(sockfd, rcpt_to_response, sizeof(rcpt_to_response), 0) == -1) {
        perror("recv");
        close(sockfd);
        return -1;
    }

    // Send the DATA command
    char data_command[1024];
    sprintf(data_command, "DATA\r\n");
    if (send(sockfd, data_command, strlen(data_command), 0) == -1) {
        perror("send");
        close(sockfd);
        return -1;
    }

    // Receive the DATA response
    char data_response[1024];
    if (recv(sockfd, data_response, sizeof(data_response), 0) == -1) {
        perror("recv");
        close(sockfd);
        return -1;
    }

    // Send the email message
    char email_message[1024];
    sprintf(email_message, "From: %s\r\nTo: %s\r\nSubject: %s\r\n\r\n%s\r\n", sender, recipient, subject, body);
    if (send(sockfd, email_message, strlen(email_message), 0) == -1) {
        perror("send");
        close(sockfd);
        return -1;
    }

    // Send the QUIT command
    char quit_command[1024];
    sprintf(quit_command, "QUIT\r\n");
    if (send(sockfd, quit_command, strlen(quit_command), 0) == -1) {
        perror("send");
        close(sockfd);
        return -1;
    }

    // Close the socket
    close(sockfd);

    return 0;
}

// Main function
int main() {
    // Send the email
    if (send_email(SENDER_ADDRESS, RECIPIENT_ADDRESS, SUBJECT, BODY) == -1) {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}