//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define MAX_EMAIL_LENGTH 256
#define MAX_MESSAGE_LENGTH 1024
#define MAX_SUBJECT_LENGTH 128
#define PORT 110

typedef struct {
    char email[MAX_EMAIL_LENGTH];
    char subject[MAX_SUBJECT_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
} Email;

void clear_buffer(char *buffer) {
    memset(buffer, 0, sizeof(buffer));
}

void prompt_email(Email *email) {
    printf("Enter recipient email: ");
    fgets(email->email, MAX_EMAIL_LENGTH, stdin);
    email->email[strcspn(email->email, "\n")] = 0;  // Remove newline character

    printf("Enter subject: ");
    fgets(email->subject, MAX_SUBJECT_LENGTH, stdin);
    email->subject[strcspn(email->subject, "\n")] = 0;  // Remove newline character

    printf("Enter message body: ");
    fgets(email->message, MAX_MESSAGE_LENGTH, stdin);
    email->message[strcspn(email->message, "\n")] = 0;  // Remove newline character
}

int connect_to_server(const char *hostname) {
    struct sockaddr_in server_address;
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    
    if (sockfd < 0) {
        perror("Unable to create socket");
        exit(EXIT_FAILURE);
    }
    
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    
    if (inet_pton(AF_INET, hostname, &server_address.sin_addr) <= 0) {
        perror("Invalid address / Address not supported");
        exit(EXIT_FAILURE);
    }

    if (connect(sockfd, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Connection failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    return sockfd;
}

void send_email(int sockfd, Email *email) {
    char buffer[2048];
    clear_buffer(buffer);
    
    snprintf(buffer, sizeof(buffer), "USER %s\r\n", email->email);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0); // Read response
    
    snprintf(buffer, sizeof(buffer), "PASS your_password_here\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0); // Read response
    
    snprintf(buffer, sizeof(buffer), "MAIL FROM:<your_email@example.com>\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0); // Read response
    
    snprintf(buffer, sizeof(buffer), "RCPT TO:<%s>\r\n", email->email);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0); // Read response
    
    snprintf(buffer, sizeof(buffer), "DATA\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0); // Read response
    
    snprintf(buffer, sizeof(buffer), "Subject: %s\r\n\r\n%s\r\n.\r\n", email->subject, email->message);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0); // Read response
    
    snprintf(buffer, sizeof(buffer), "QUIT\r\n");
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer), 0); // Read response
}

int main() {
    Email email;
    const char *hostname = "mail.example.com"; // Replace with your mail server

    prompt_email(&email);
    
    int sockfd = connect_to_server(hostname);
    send_email(sockfd, &email);
    
    close(sockfd);
    return 0;
}