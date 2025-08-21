//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SMTP_PORT 587
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void send_email(const char *from, const char *to, const char *subject, const char *body) {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        error("Failed to create socket");
    }

    // Set up the server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    if (inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr) <= 0) {
        error("Invalid address");
    }

    // Connect to the SMTP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection failed");
    }

    // Read the server response
    read(sockfd, buffer, BUFFER_SIZE);
    printf("%s", buffer);

    // Login to SMTP (Example using dummy credentials)
    send(sockfd, "EHLO localhost\r\n", 17, 0);
    read(sockfd, buffer, BUFFER_SIZE);
    printf("%s", buffer);
    
    // Specify the sender's email
    char command[256];
    snprintf(command, sizeof(command), "MAIL FROM:<%s>\r\n", from);
    send(sockfd, command, strlen(command), 0);
    read(sockfd, buffer, BUFFER_SIZE);
    printf("%s", buffer);
    
    // Specify the recipient's email
    snprintf(command, sizeof(command), "RCPT TO:<%s>\r\n", to);
    send(sockfd, command, strlen(command), 0);
    read(sockfd, buffer, BUFFER_SIZE);
    printf("%s", buffer);
    
    // Start the data section
    send(sockfd, "DATA\r\n", 7, 0);
    read(sockfd, buffer, BUFFER_SIZE);
    printf("%s", buffer);

    // Construct the email message
    char email[1024];
    snprintf(email, sizeof(email), "Subject: %s\r\n\r\n%s\r\n.\r\n", subject, body);
    send(sockfd, email, strlen(email), 0);
    read(sockfd, buffer, BUFFER_SIZE);
    printf("%s", buffer);

    // Close the connection
    send(sockfd, "QUIT\r\n", 7, 0);
    read(sockfd, buffer, BUFFER_SIZE);
    printf("%s", buffer);

    close(sockfd);
}

int main() {
    char from[100], to[100], subject[100], body[512];

    printf("Welcome to Simple Email Client\n");
    printf("Please enter your email: ");
    fgets(from, sizeof(from), stdin);
    strcspn(from, "\n"); // Remove newline character

    printf("Please enter recipient email: ");
    fgets(to, sizeof(to), stdin);
    strcspn(to, "\n"); // Remove newline character

    printf("Please enter email subject: ");
    fgets(subject, sizeof(subject), stdin);
    strcspn(subject, "\n"); // Remove newline character

    printf("Please enter email body: ");
    fgets(body, sizeof(body), stdin);
    strcspn(body, "\n"); // Remove newline character

    // Send the email
    send_email(from, to, subject, body);

    printf("Email sent successfully!\n");
    return 0;
}