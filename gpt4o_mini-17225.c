//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

// SMTP Commands
#define HELO "HELO localhost\r\n"
#define MAIL_FROM "MAIL FROM: <sender@example.com>\r\n"
#define RCPT_TO "RCPT TO: <recipient@example.com>\r\n"
#define DATA "DATA\r\n"
#define QUIT "QUIT\r\n"

// Function to handle sending the email
void send_email(int sockfd, const char* subject, const char* body) {
    char buffer[1024];
    
    // Sending HELO command
    send(sockfd, HELO, strlen(HELO), 0);
    recv(sockfd, buffer, sizeof(buffer)-1, 0);
    printf("%s", buffer);

    // Sending Mail From
    send(sockfd, MAIL_FROM, strlen(MAIL_FROM), 0);
    recv(sockfd, buffer, sizeof(buffer)-1, 0);
    printf("%s", buffer);

    // Sending Recipient
    send(sockfd, RCPT_TO, strlen(RCPT_TO), 0);
    recv(sockfd, buffer, sizeof(buffer)-1, 0);
    printf("%s", buffer);

    // Sending DATA
    send(sockfd, DATA, strlen(DATA), 0);
    recv(sockfd, buffer, sizeof(buffer)-1, 0);
    printf("%s", buffer);
    
    // Send email headers and body
    snprintf(buffer, sizeof(buffer), "Subject: %s\r\n\r\n%s\r\n.\r\n", subject, body);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer)-1, 0);
    printf("%s", buffer);
    
    // Sending QUIT command
    send(sockfd, QUIT, strlen(QUIT), 0);
    recv(sockfd, buffer, sizeof(buffer)-1, 0);
    printf("%s", buffer);
}

int main() {
    const char *smtp_server = "smtp.example.com"; // SMTP server address
    const int port = 25; // SMTP port
    int sockfd;
    struct sockaddr_in server_addr;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Setting up the server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    
    // Convert IPv4 and IPv6 addresses from text to binary form
    if (inet_pton(AF_INET, smtp_server, &server_addr.sin_addr) <= 0) {
        perror("Invalid address/ Address not supported");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    // Connect to the SMTP server
    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    
    char subject[100], body[1000];
    printf("Enter email subject: ");
    fgets(subject, sizeof(subject), stdin);
    printf("Enter email body: ");
    fgets(body, sizeof(body), stdin);

    // Send the email
    send_email(sockfd, subject, body);

    // Closing the socket
    close(sockfd);

    return 0;
}