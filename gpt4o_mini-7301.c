//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SMTP_PORT 587
#define SMTP_SERVER "smtp.example.com"
#define BUFFER_SIZE 1024

void send_command(int sockfd, const char *cmd) {
    send(sockfd, cmd, strlen(cmd), 0);
    char response[BUFFER_SIZE];
    recv(sockfd, response, sizeof(response) - 1, 0);
    response[BUFFER_SIZE - 1] = '\0';  // Null terminate
    printf("Server Response: %s", response);
}

void send_email(const char *from, const char *to, const char *subject, const char *body) {
    int sockfd;
    struct sockaddr_in server_addr;

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Define server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to SMTP server
    printf("Connecting to SMTP server at %s:%d...\n", SMTP_SERVER, SMTP_PORT);
    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    
    // Read server response
    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    buffer[BUFFER_SIZE - 1] = '\0';  // Null terminate
    printf("Server Response: %s", buffer);

    // Send HELO command
    send_command(sockfd, "HELO localhost\r\n");

    // Start mail transaction
    send_command(sockfd, "MAIL FROM:<");
    send(sockfd, from, strlen(from), 0);
    send(sockfd, ">\r\n", 4, 0);
    
    // Recipient specification
    send_command(sockfd, "RCPT TO:<");
    send(sockfd, to, strlen(to), 0);
    send(sockfd, ">\r\n", 4, 0);

    // Data command
    send_command(sockfd, "DATA\r\n");

    // Send email content
    send(sockfd, "Subject: ", 9, 0);
    send(sockfd, subject, strlen(subject), 0);
    send(sockfd, "\r\n\r\n", 4, 0);
    send(sockfd, body, strlen(body), 0);
    send(sockfd, "\r\n.\r\n", 5, 0);  // End the data

    // Server response for data end
    send_command(sockfd, "QUIT\r\n");

    // Close the socket
    close(sockfd);
}

int main() {
    const char *from = "me@example.com";
    const char *to = "you@example.com";
    const char *subject = "Greetings from a Whimsical SMTP Client!";
    const char *body = "Hello there!\nThis is an email sent from our creative SMTP client!\nWishing you a great day ahead!\nCheers!";

    send_email(from, to, subject, body);

    return 0;
}