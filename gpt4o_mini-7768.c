//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024
#define SMTP_PORT 587

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int connect_to_smtp(const char *hostname) {
    int sockfd;
    struct sockaddr_in server_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("Error opening socket");
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    server_addr.sin_addr.s_addr = inet_addr(hostname);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Connecting to SMTP server failed");
    }

    return sockfd;
}

void send_command(int sockfd, const char *cmd, char *response) {
    send(sockfd, cmd, strlen(cmd), 0);
    send(sockfd, "\r\n", 2, 0);
    recv(sockfd, response, BUFFER_SIZE - 1, 0);
}

void authenticate(int sockfd, const char *username, const char *password) {
    char command[BUFFER_SIZE];
    char response[BUFFER_SIZE];

    // Start Authentication
    send_command(sockfd, "EHLO localhost", response);
    printf("%s", response);

    // Begin login
    send_command(sockfd, "AUTH LOGIN", response);
    printf("%s", response);

    // Sending username
    sprintf(command, "%s", username);
    send_command(sockfd, command, response);
    printf("%s", response);

    // Sending password
    sprintf(command, "%s", password);
    send_command(sockfd, command, response);
    printf("%s", response);
}

void send_email(int sockfd, const char *from, const char *to, const char *subject, const char *message) {
    char command[BUFFER_SIZE];
    char response[BUFFER_SIZE];

    // Set sender
    sprintf(command, "MAIL FROM: <%s>", from);
    send_command(sockfd, command, response);
    printf("%s", response);

    // Set recipient
    sprintf(command, "RCPT TO: <%s>", to);
    send_command(sockfd, command, response);
    printf("%s", response);

    // Begin data segment
    send_command(sockfd, "DATA", response);
    printf("%s", response);

    // Send email headers and message
    sprintf(command, "Subject: %s\r\nFrom: %s\r\nTo: %s\r\n\r\n%s\r\n.", subject, from, to, message);
    send(sockfd, command, strlen(command), 0);
    
    // End data segment
    recv(sockfd, response, BUFFER_SIZE - 1, 0); // read the response
    printf("%s", response);
    
    send_command(sockfd, ".", response);
    printf("%s", response);
}

int main() {
    const char *smtp_server = "your.smtp.server";  // Replace this with your SMTP server
    const char *username = "your.email@example.com"; // Replace with your email
    const char *password = "yourpassword";            // Replace with your password
    const char *from = "your.email@example.com";      // Replace with your email
    const char *to = "recipient@example.com";          // Replace with recipient's email
    const char *subject = "Peaceful SMTP Test";
    const char *message = "Hello, this is a peaceful test message sent from my SMTP client in C!";

    int sockfd = connect_to_smtp(smtp_server);

    char response[BUFFER_SIZE];
    recv(sockfd, response, BUFFER_SIZE - 1, 0);
    printf("%s", response);

    authenticate(sockfd, username, password);
    send_email(sockfd, from, to, subject, message);

    // Ending session
    send_command(sockfd, "QUIT", response);
    printf("%s", response);

    close(sockfd);
    return 0;
}