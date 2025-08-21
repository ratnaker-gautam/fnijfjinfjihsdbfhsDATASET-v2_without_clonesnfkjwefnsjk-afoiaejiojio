//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: mind-bending
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 25
#define BUFFER_SIZE 1024

void error_exit(const char *msg) {
    perror(msg);
    exit(1);
}

void smtp_greet(int sockfd) {
    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    printf("SERVER: %s", buffer);
}

void smtp_auth(int sockfd, const char *username, const char *password) {
    char buffer[BUFFER_SIZE];

    // EHLO command
    send(sockfd, "EHLO localhost\r\n", 17, 0);
    smtp_greet(sockfd);
    
    // AUTH LOGIN command
    send(sockfd, "AUTH LOGIN\r\n", 13, 0);
    smtp_greet(sockfd);

    // Base64 encode username and password
    char *base64_username = "encoded_username"; // Replace with real Base64
    char *base64_password = "encoded_password"; // Replace with real Base64

    // Send username
    snprintf(buffer, sizeof(buffer), "%s\r\n", base64_username);
    send(sockfd, buffer, strlen(buffer), 0);
    smtp_greet(sockfd);

    // Send password
    snprintf(buffer, sizeof(buffer), "%s\r\n", base64_password);
    send(sockfd, buffer, strlen(buffer), 0);
    smtp_greet(sockfd);
}

void smtp_send_email(int sockfd, const char *from, const char *to, const char *subject, const char *body) {
    char buffer[BUFFER_SIZE];

    // MAIL FROM command
    snprintf(buffer, sizeof(buffer), "MAIL FROM: <%s>\r\n", from);
    send(sockfd, buffer, strlen(buffer), 0);
    smtp_greet(sockfd);

    // RCPT TO command
    snprintf(buffer, sizeof(buffer), "RCPT TO: <%s>\r\n", to);
    send(sockfd, buffer, strlen(buffer), 0);
    smtp_greet(sockfd);

    // DATA command
    send(sockfd, "DATA\r\n", 7, 0);
    smtp_greet(sockfd);

    // Compose email
    snprintf(buffer, sizeof(buffer), "Subject: %s\r\n\r\n%s\r\n.\r\n", subject, body);
    send(sockfd, buffer, strlen(buffer), 0);
    smtp_greet(sockfd);
}

int main(int argc, char *argv[]) {
    if (argc != 5) {
        fprintf(stderr, "Usage: %s <smtp_server> <from_email> <to_email> <subject>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *smtp_server = argv[1];
    const char *from_email = argv[2];
    const char *to_email = argv[3];
    const char *subject = argv[4];
    const char *body = "This is a test email sent from my SMTP client!";

    int sockfd;
    struct sockaddr_in server_addr;

    // The tale begins with a socket creation
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        error_exit("Socket creation failed");
    }

    // Set up the server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);

    // Convert the SMTP server's address
    if (inet_pton(AF_INET, smtp_server, &server_addr.sin_addr) <= 0) {
        error_exit("Invalid address/Address not supported");
    }

    // An adventure to connect the socket unfolds
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error_exit("Connection failed");
    }

    smtp_greet(sockfd);
    smtp_auth(sockfd, "your_username", "your_password"); // Introduce your secret identity

    smtp_send_email(sockfd, from_email, to_email, subject, body); // Dispatch the message

    // The story concludes
    send(sockfd, "QUIT\r\n", 7, 0);
    smtp_greet(sockfd);

    close(sockfd);
    return 0;
}