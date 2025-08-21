//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define MAX_EMAIL_LENGTH 256
#define MAX_BUFFER_SIZE 1024
#define SMTP_PORT 587

// Function prototypes
void send_email(const char *smtp_server, const char *from_email, const char *to_email, const char *subject, const char *body);
void smtp_auth(int sockfd, const char *username, const char *password);

int main() {
    char smtp_server[MAX_EMAIL_LENGTH];
    char from_email[MAX_EMAIL_LENGTH];
    char to_email[MAX_EMAIL_LENGTH];
    char subject[MAX_EMAIL_LENGTH];
    char body[MAX_BUFFER_SIZE];
    
    // Input SMTP server details
    printf("Enter SMTP server (e.g., smtp.gmail.com): ");
    fgets(smtp_server, sizeof(smtp_server), stdin);
    smtp_server[strcspn(smtp_server, "\n")] = 0;  // Remove newline character
    
    // Input sender and recipient email
    printf("Enter your email: ");
    fgets(from_email, sizeof(from_email), stdin);
    from_email[strcspn(from_email, "\n")] = 0;  // Remove newline character

    printf("Enter recipient email: ");
    fgets(to_email, sizeof(to_email), stdin);
    to_email[strcspn(to_email, "\n")] = 0;  // Remove newline character

    // Input subject and body
    printf("Enter subject: ");
    fgets(subject, sizeof(subject), stdin);
    subject[strcspn(subject, "\n")] = 0;  // Remove newline character

    printf("Enter email body (end with a line containing only '.'): ");
    char temp_buffer[MAX_BUFFER_SIZE];
    strcpy(body, "");
    while (1) {
        fgets(temp_buffer, sizeof(temp_buffer), stdin);
        if (strcmp(temp_buffer, ".\n") == 0) {
            break;  // End input on a line with only '.'
        }
        strcat(body, temp_buffer);
    }

    // Send email
    send_email(smtp_server, from_email, to_email, subject, body);
    
    return 0;
}

void send_email(const char *smtp_server, const char *from_email, const char *to_email, const char *subject, const char *body) {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[MAX_BUFFER_SIZE];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Set up server address struct
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    
    // Convert server address from text to binary
    if (inet_pton(AF_INET, smtp_server, &server_addr.sin_addr) <= 0) {
        perror("Invalid address/ Address not supported");
        exit(1);
    }

    // Connect to SMTP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        close(sockfd);
        exit(1);
    }

    // Read greeting from server
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s", buffer);

    // Send HELO command
    sprintf(buffer, "HELO localhost\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s", buffer);

    // Authenticate user (dummy username and password)
    smtp_auth(sockfd, "your_username", "your_password");  // Replace with actual username and password

    // Set sender
    sprintf(buffer, "MAIL FROM:<%s>\r\n", from_email);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s", buffer);

    // Set recipient
    sprintf(buffer, "RCPT TO:<%s>\r\n", to_email);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s", buffer);

    // Send DATA command
    send(sockfd, "DATA\r\n", 7, 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s", buffer);

    // Send email headers and body
    sprintf(buffer, "Subject: %s\r\n\r\n%s\r\n.\r\n", subject, body);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s", buffer);

    // Send QUIT command
    send(sockfd, "QUIT\r\n", 7, 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s", buffer);

    close(sockfd);
}

void smtp_auth(int sockfd, const char *username, const char *password) {
    char buffer[MAX_BUFFER_SIZE];
    
    // For the sake of brevity, we're simulating an authentication process
    sprintf(buffer, "AUTH LOGIN\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s", buffer);

    // In a real implementation, base64 encode username/password before sending
    sprintf(buffer, "%s\r\n", username);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s", buffer);

    sprintf(buffer, "%s\r\n", password);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s", buffer);
}